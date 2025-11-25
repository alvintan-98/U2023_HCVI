///////////////////////////////////////////////////////////////////
// Name:          UTL_ModDemodPlotSocket.h
// Purpose:       External Plotter Socket Client
// Author:        James Kondel
// Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
// Rev          Date            Comment
// ---          ----            -------
// 0.0          Apr 23, 2013    Created
///////////////////////////////////////////////////////////////////
#pragma once

#ifndef _MOD_PLOT_SOCKET_H_
#define _MOD_PLOT_SOCKET_H_

#include "Unison.h"
#include <string.h>
#include <netinet/in.h>

namespace UTL {
    namespace APPS {

        #define PLOT_ERR_NO_SOCK -1 
        #define PLOT_ERR_TALK_FAILED -2
        #define PLOT_EXTERNAL_PORT 8888
        //#define PLOT_EXTERNAL_ADDR "127.0.0.1"
        #define PLOT_EXTERNAL_ADDR "159.75.48.219"
        //#define PLOT_EXTERNAL_ADDR "159.75.48.218"
         
        class PlotSocket
        {
          public:
            PlotSocket();
           ~PlotSocket();
           
            int Connect(std::string ipAddress, unsigned portNumber);
            void Disconnect();
            
            bool IsConnected(){return(m_connected);};
            
            int Write(const void *data, const size_t &numBytes);
            int WriteTDR (const StringS  &workspaceName, 
                          const StringS  &plotName,
                          const StringS  &traceName,
                          const BasicVar &data);
        
            void DecodeBasicVar(SiteIter sp, const BasicVar &data, int &arySize, double *&aryPtr);
        
          private:
              int         m_socketHandle;  
            sockaddr_in m_plotAddress;
            
            std::string m_IpAddress;
            unsigned    m_PortNumber;
            bool        m_connected;
        
            int WriteHeader (const StringS workspaceName, const StringS plotName, void *data, const size_t numBytes);
        };
    }; // namespace APPS
};     // namespace UTL

#endif
