///////////////////////////////////////////////////////////////////
// Name:          ModDemodPlotSocket.cpp
// Purpose:       External Plotter Socket Client
// Author:        James Kondel
// Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
// Rev          Date            Comment
// ---          ----            -------
// 0.0          Apr 23, 2013    Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodPlotSocket.h"

#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>


namespace UTL {
    namespace APPS {

FloatS1D storageS1D;

PlotSocket::PlotSocket()
{
    m_socketHandle = 0;
    m_IpAddress    = "";
    m_PortNumber   = 0;
    m_connected    = false;
}

PlotSocket::~PlotSocket() { Disconnect(); }

int PlotSocket::Connect(std::string ipAddress, unsigned portNumber)
{
    //    m_connected = false;

    if (!m_connected)
    {
        std::cout << "Connecting to socket: " << ipAddress << " " << portNumber << std::endl;
        if ((m_socketHandle = socket(PF_INET, SOCK_STREAM, 0)) == -1)
        {
            fprintf(stderr, "PlotSocket::Unable to create Socket!\n");
            return (PLOT_ERR_NO_SOCK);
        };

        // Set socket options
        struct timeval tv;

        tv.tv_sec  = 1; // Timeout is 1 second
        tv.tv_usec = 0;

        //        setsockopt(m_socketHandle, SOL_SOCKET, SO_RCVTIMEO, (char *)&tv,
        //        sizeof(struct timeval));

        int flag = 1;
        setsockopt(m_socketHandle, IPPROTO_TCP, TCP_NODELAY, &flag, sizeof(int));
        //        setsockopt(m_socketHandle, IPPROTO_TCP, TCP_NODELAY, (char
        //        *)&flag, sizeof(int));
        //        setsockopt(m_socketHandle, SOL_TCP, TCP_NODELAY, (char *)&flag,
        //        sizeof(int));

        memset(&m_plotAddress, 0, sizeof(struct sockaddr_in));

        m_plotAddress.sin_family      = PF_INET;
        m_plotAddress.sin_port        = htons(portNumber);
        m_plotAddress.sin_addr.s_addr = inet_addr(ipAddress.c_str()); // IP Address

        if (connect(m_socketHandle, (struct sockaddr *)&m_plotAddress, sizeof(struct sockaddr_in)) == -1)
            return (PLOT_ERR_NO_SOCK);

        m_IpAddress  = ipAddress;
        m_PortNumber = portNumber;
        m_connected  = true;
    }
    return (0);
}

void PlotSocket::Disconnect()
{
    if (m_socketHandle)
    {
        close(m_socketHandle);
        m_socketHandle = 0;
        std::cout << "PlotSocket::Disconnect" << std::endl;
    }

    //    m_socketHandle = 0;
    //    m_IpAddress    = "";
    //    m_PortNumber   = 0;
    m_connected = false;
    //    memset(&m_plotAddress,0,sizeof(struct sockaddr_in));
}

int PlotSocket::Write(const void *data, const size_t &numBytes)
{

    if (m_connected)
    {
        // printf( "Sending %s", commandString.c_str());
        if (send(m_socketHandle, data, numBytes, 0) == -1)
            return (PLOT_ERR_TALK_FAILED);
    }
    else
        fprintf(stderr, "PlotSocket::Write:: Not connected!\n");

    return (0);
}

// Write Trace Data Record to socket
int PlotSocket::WriteTDR(const StringS &workspaceName, const StringS &plotName, const StringS &traceName,
                         const BasicVar &data)
{
    unsigned char tempU1;
    unsigned int  tempU4;
    unsigned int  recLen;
    std::string   tempString;
    double *      ary;
    int           site = 1; // TODO:  Remove hardcode
    int           arySize;
    int           retVal = 0;

    if (m_connected)
    {
        // Cork the socket (hold data until uncork)
        int on = 1;
        setsockopt(m_socketHandle, SOL_TCP, TCP_CORK, &on, sizeof(int));

        //        std::cout << "\nWriteTDR" << std::endl;
        //        std::cout << workspaceName << " " << plotName << " " << traceName
        //        << std::endl;

        for (SiteIter sp = ActiveSites.Begin(); !sp.End(); ++sp)
        {
            for (int i = 0; i < 5; ++i)
            {
                if (retVal == PLOT_ERR_TALK_FAILED)
                {
                    std::cout << "OH NO!!!  Write failed! -- Reconnecting" << std::endl;
                    Disconnect();
                    Connect(m_IpAddress, m_PortNumber);
                }

                // Decode the double data first to get the array and size
                DecodeBasicVar(sp, data, arySize, ary);
                //                std::cout << "Ary size: " << arySize << std::endl;
                //                std::cout << "strt ptr[0]: " << ary[0] << std::endl;
                //                std::cout << "strt ptr[1]: " << ary[1] << std::endl;

                // REC_ORD 0 = Little Endian
                tempU1 = 0;
                retVal = Write(&tempU1, 1);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;

                // REC_LEN
                recLen = 4 + workspaceName.Length() + 4 + plotName.Length() + 4 + traceName.Length() +
                         1 +          // Site number
                         4 +          // Data length
                         arySize * 8; // double data
                //                std::cout << "Rec length: " << recLen << std::endl;
                retVal = Write(&recLen, 4);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;

                // REC_TYP
                tempU1 = 1;
                retVal = Write(&tempU1, 1);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;

                // REC_VER
                tempU1 = 1;
                retVal = Write(&tempU1, 1);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;

                // WRKSP_HANDLE
                tempString = workspaceName.GetText();
                tempU4     = tempString.size();
                retVal     = Write(&tempU4, 4);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;
                retVal = Write(tempString.c_str(), tempU4);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;

                // PLOT_HANDLE
                tempString = plotName.GetText();
                tempU4     = tempString.size();
                retVal     = Write(&tempU4, 4);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;
                retVal = Write(tempString.c_str(), tempU4);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;

                // TRACE_HANDLE
                //                tempString = traceName.GetText();
                std::stringstream ss;
                ss << (int)(*sp);
                tempString = ss.str();
                tempString += "_" + traceName.GetText();
                tempU4 = tempString.size();
                retVal = Write(&tempU4, 4);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;
                retVal = Write(tempString.c_str(), tempU4);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;

                // Site number
                tempU1 = (int)*sp; // 1;
                retVal = Write(&tempU1, 1);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;

                // Data length
                tempU4 = arySize; //*8;
                retVal = Write(&tempU4, 4);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;

                // Double data
                retVal = Write(ary, arySize * 8);
                if (retVal == PLOT_ERR_TALK_FAILED)
                    continue;
                else
                    break;
            } // Site loop
        }
        // Uncork
        on = 0;
        setsockopt(m_socketHandle, SOL_TCP, TCP_CORK, &on, sizeof(int));
    }
    return (0);
}

// Decodes a basic var for a particular site
// Returns a double pointer
void PlotSocket::DecodeBasicVar(SiteIter sp, const BasicVar &data, int &arySize, double *&aryPtr)
{
    SV_TYPE sv_type = data.GetType();
    double *endPtr  = NULL;
    SITE    s       = sp.GetValue();

    if (sv_type == UTL::SV_FLOAT)
    {
        switch (data.GetConfig())
        {
        case UTL::SV_ARRAY_S1D:
            arySize = data.GetFloatS1D().GetSize();
            storageS1D.Resize(arySize);
            storageS1D = data.GetFloatS1D();
            storageS1D.GetPointers(aryPtr, endPtr);
            break;
        case UTL::SV_ARRAY_S2D:
            break;
        case UTL::SV_ARRAY_M1D:
            arySize = data.GetFloatM1D()[s].GetFloatS1D().GetSize();
            storageS1D.Resize(arySize);
            storageS1D = data.GetFloatM1D()[s].GetFloatS1D();
            storageS1D.GetPointers(aryPtr, endPtr);
            break;
        case UTL::SV_ARRAY_M2D:
        default:
            break;
        }
    }
}

    }; // namespace APPS
};     // namespace UTL         
