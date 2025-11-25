#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <boost/algorithm/string/predicate.hpp>
#include "WebServer.h"
#include "include/split.h"

using namespace std;
using namespace LTXC;


//-----------------------------------------------------------------------------
//
// This constructor does not actually start up the server. The run method
// must be called in order to serve clients.
//
//-----------------------------------------------------------------------------

WebServer::WebServer()
{
    serverSock = Uipc::makeServerSocket();
}


//-----------------------------------------------------------------------------
//
// This destructor will stop the server if it is running.
//
//-----------------------------------------------------------------------------

WebServer::~WebServer()
{
    serverSock.shutdown();
    serverSock.close();

    if (serverThread.joinable())
        serverThread.join();
}


//-----------------------------------------------------------------------------
//
// Returns the IP address and port that the server is listening on.
//
//-----------------------------------------------------------------------------

string WebServer::getAddress()
{
    stringstream str;
    str << Uipc::getHostname() << ':' << serverSock.getPort();
    return str.str();
}


//-----------------------------------------------------------------------------
//
// Starts the web server running in a separate thread so that the calling
// thread can continue on.
//
//-----------------------------------------------------------------------------

void WebServer::run()
{
    serverThread = thread(runLoop, this);
}


//-----------------------------------------------------------------------------
//
// Static thread wrapper to call the real loop method.
//
//-----------------------------------------------------------------------------

void WebServer::runLoop(WebServer *server)
{
    server->loop();
}


//-----------------------------------------------------------------------------
//
// This is the main web server loop.
//
//-----------------------------------------------------------------------------

void WebServer::loop()
{
    // Keep going until the server is shut down

    while (serverSock.isValid())
    {
        Uipc::RawSocket s;

        // Wait for a request

        do
        {
            s = accept(serverSock, 0, 0);
        }
        while (errno == EINTR);

        if (s.isValid())
        {
            // Service it

            Uipc::BufferedSocket sock(s);

            string request = readRequest(sock);
            vector<string> params = split(request, " ");

            if (params[0] == "GET")
                sendFile(sock, params[1]);
            else
                sendError(sock, "400 Bad Request");
        }
    }
}


//-----------------------------------------------------------------------------
//
// Reads the first line of the http request from a client.
//
//-----------------------------------------------------------------------------

string WebServer::readRequest(Uipc::BufferedSocket &sock)
{
    string request;

    char ch;
    do
    {
        sock.read(&ch, 1);
        request += ch;
    }
    while (ch != '\n');

    return request;
}


//-----------------------------------------------------------------------------
//
// Makes the http response header which can be sent back to a client.
//
//-----------------------------------------------------------------------------

string WebServer::makeHeader(const char *response, int contentLength, const char *contentType)
{
    stringstream header;
    header << "HTTP/1.1 " << response << "\r\n";
    header << "Content-Length: " << contentLength << "\r\n";
    header << "Content-Type: " << contentType << "\r\n";
    header << "Connection: Closed\r\n";
    header << "\r\n";

    return header.str();
}


//-----------------------------------------------------------------------------
//
// Sends the contents of a file back to the client.
//
//-----------------------------------------------------------------------------

void WebServer::sendFile(Uipc::BufferedSocket &sock, const string &filename)
{
    int fd = open(filename.c_str(), O_RDONLY, 0);
    if (fd)
    {
        struct stat statBuf;
        fstat(fd, &statBuf);

        // Only read normal files, not directories, etc.

        if (S_ISREG(statBuf.st_mode))
        {
            off_t size = statBuf.st_size;

            // Send the header to the client

            string header = makeHeader("200 OK", size, contentType(filename));
            sock.write(header.c_str(), header.length());

            // Now send the contents of the file

            while (size > 0)
            {
                char buffer[1024];

                int n = (size > 1024) ? 1024 : size;
                read(fd, buffer, n);
                sock.write(buffer, n);

                size -= n;
            }

            sock.flush();
        }
        else
            sendError(sock, "404 Not Found");
    
        close(fd);
    }
    else
        sendError(sock, "404 Not Found");
}


//-----------------------------------------------------------------------------
//
// Sends an error response back to the client.
//
//-----------------------------------------------------------------------------

void WebServer::sendError(Uipc::BufferedSocket &sock, const char *response)
{
    string header = makeHeader(response, 0, "text/html");
    sock.write(header.c_str(), header.length());
    sock.flush();
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

const char *WebServer::contentType(const string &filename)
{
    if (boost::algorithm::ends_with(filename, ".css"))
        return "text/css";
    else if (boost::algorithm::ends_with(filename, ".js"))
        return "text/javascript";
    else
        return "text/html";
}

