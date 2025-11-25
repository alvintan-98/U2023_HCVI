//-----------------------------------------------------------------------------
//
// This class implements a simple http web server.
//
//-----------------------------------------------------------------------------

#include "uipc/UipcBufferedSocket.h"
#include <thread>

#pragma once


class WebServer
{
public:
    WebServer();
    ~WebServer();

    std::string getAddress();
    void run();

private:
    // Methods

    static void runLoop(WebServer *server);
    void loop();
    std::string readRequest(LTXC::Uipc::BufferedSocket &sock);
    std::string makeHeader(const char *response, int contentLength, const char *contentType);
    void sendFile(LTXC::Uipc::BufferedSocket &sock, const std::string &filename);
    void sendError(LTXC::Uipc::BufferedSocket &sock, const char *message);
    const char *contentType(const std::string &filename);

    // Data

    LTXC::Uipc::RawSocket serverSock;
    std::thread serverThread;
};

