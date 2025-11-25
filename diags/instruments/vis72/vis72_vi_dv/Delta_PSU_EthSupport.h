#pragma once

/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <string>



static int sockfd;
    
class Delta_PSU_EthSupport
{
public:
    Delta_PSU_EthSupport();
    virtual ~Delta_PSU_EthSupport();

    static void initDelta( std::string ipAdress);
    static void error(const char *msg);
    static void setVoltage( double voltage );
    static void setCurrent( double current );
    static double measureCurrent();
    static void DeinitDelta();
    static void DeltaWrite( std::ostringstream&  msg );
    static void DeltaWrite( const char *msg );
    static std::string DeltaRead();
private:

};
