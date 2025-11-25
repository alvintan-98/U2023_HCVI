#include "CapSocket.h"
#include "CapCommunicator.h"
#include "cosmlib/exception/Abort.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/tracelog/TraceLog.h"

#include <cstddef>
#include <exception>
#include <map>
#include <memory>
#include <netdb.h>
#include <optional>
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/epoll.h>
#include <vector>
#include <chrono>
#include <future>


namespace LTXC::Cosmos::CapSocket {
    namespace {
        int connectNonBlockingSocket(sockaddr_in& connAddr, int hport)
        {
            int sockfd = socket(AF_INET, SOCK_STREAM, 0);
            if (sockfd == -1)
            {
                TraceLog::error(__PRETTY_FUNCTION__) << __LINE__ << ": socket error " << strerror(errno) << std::endl;
                COSMOS_THROW(RuntimeError, "CapSocket::connectNonBlockingSocket() Connect error",
                             ("Creating socket, " + ErrorData::getSysErrNumString(errno)));
            }

            int flags = fcntl(sockfd, F_GETFL, 0);
            if (flags == -1)
            {
                TraceLog::error(__PRETTY_FUNCTION__) << __LINE__ << ": fcntl error " << strerror(errno) << std::endl;
                close(sockfd);
                return -1;
            }

            // Set so sock does not inherit into children
            int ret = fcntl(sockfd, F_SETFD, FD_CLOEXEC);
            if (ret == -1)
            {
                TraceLog::error(__PRETTY_FUNCTION__) << __LINE__ << ": fcntl error " << strerror(errno) << std::endl;
                close(sockfd);
                return -1;
            }

            ret = fcntl(sockfd, F_SETFL, flags | O_NONBLOCK);
            if (ret == -1)
            {
                TraceLog::error(__PRETTY_FUNCTION__) << __LINE__ << ": fcntl error " << strerror(errno) << std::endl;
                close(sockfd);
                return -1;
            }

            connAddr.sin_port = htons(hport);


#ifdef CAP_VERBOSE
            std::cout << " CapArea, connecting to addr="
                      << connAddr.sin_family << " "
                      << ((connAddr.sin_addr.s_addr >> 24) & 0xff) << "."
                      << ((connAddr.sin_addr.s_addr >> 16) & 0xff) << "."
                      << ((connAddr.sin_addr.s_addr >> 8) & 0xff) << "."
                      << ((connAddr.sin_addr.s_addr) & 0xff) << "."
                      << ntohs(connAddr.sin_port)
                      << ", errCode=" << ecode
                      << ", hname=" << hname
                      << std::endl;
#endif
            // This will be tested by epoll / getsockopt below
            std::ignore = connect(sockfd, (struct sockaddr*)&connAddr, sizeof(connAddr));
            return sockfd;
        }

        bool setSocketBlocking(int sockfd)
        {
            int flags = fcntl(sockfd, F_GETFL, 0);
            if (flags == -1)
            {
                close(sockfd);
                return false;
            }

            flags &= ~O_NONBLOCK;
            int ret = fcntl(sockfd, F_SETFL, flags);
            if (ret == -1)
            {
                close(sockfd);
                return false;
            }
            return true;
        }

        sockaddr_in createSockAddr(std::string const& host)
        {
            struct sockaddr_in connAddr;
            connAddr.sin_family      = AF_INET;
            connAddr.sin_addr.s_addr = htonl(INADDR_ANY);

            if (isdigit(host.front()))
            {
                int ret = inet_pton(AF_INET, host.c_str(), &connAddr.sin_addr);
                if (ret == -1)
                {
                    TraceLog::error(__PRETTY_FUNCTION__) << __LINE__ << ": inet_pton error " << host << ": " << strerror(errno) << std::endl;
                    COSMOS_THROW(RuntimeError, "CapSocket::createSockAddr() Host parse error",
                                 ("Parsing host " + host + ", " + ErrorData::getSysErrNumString(errno)));
                }
            }
            else
            {
                struct hostent* hp(gethostbyname(host.c_str()));
                if (hp)
                {
                    memcpy(&connAddr.sin_addr, hp->h_addr, hp->h_length);
                }
                else
                {
                    TraceLog::error(__PRETTY_FUNCTION__) << __LINE__ << ": gethostbyname error " << host << ": " << strerror(errno) << std::endl;
                    COSMOS_THROW(RuntimeError, "CapSocket::createSockAddr() Host parse error",
                                 ("Parsing host " + host + ", " + ErrorData::getSysErrNumString(errno)));
                }
            }
            return connAddr;
        }
    }

    PortAndSocket::PortAndSocket(int port, int sock)
        : port(port)
        , sock(sock)
    {
    }
    // If we still own the data (ie. the sock is not -1), we'll close it.
    PortAndSocket::~PortAndSocket()
    {
        if (sock != -1)
            close(sock);
    }

    PortAndSocket::PortAndSocket(PortAndSocket&& ot)
        : port(ot.port)
        , sock(ot.sock)
    {
        ot.port = ot.sock = -1;
    }

    PortAndSocket& PortAndSocket::operator=(PortAndSocket&& ot)
    {
        port    = ot.port;
        sock    = ot.sock;
        ot.port = ot.sock = -1;
        return *this;
    }

    FindOpenPortsData FindOpenPorts(std::string const& host, std::vector<int> const& portsToCheck, std::chrono::milliseconds const& timeout)
    {
        FindOpenPortsData ret {};
        std::vector<PortAndSocket> & potentialSockets = ret.open;
        std::vector<FailedPort> & failedSockets = ret.failed;

        auto connAddr = createSockAddr(host);

        int epollFd = epoll_create1(0);
        if (epollFd == -1)
        {
            COSMOS_THROW(RuntimeError, "CapSocket::FindOpenPort() Socket error",
                         ("Creating epoll, " + ErrorData::getSysErrNumString(errno)));
        }

        struct CleanupEpoll
        {
            ~CleanupEpoll()
            {
                close(fd);
            }
            int fd;
        } cleanupEpoll {epollFd};

        std::map<int, int> socketToPortMap;
        // closes any sockets in case there is an exception etc.
        struct CleanupSockets
        {
            ~CleanupSockets()
            {
                for (auto& pair : map)
                    close(pair.first);
            }
            std::map<int, int>& map;
        } cleanupSockets {socketToPortMap};

        // Create all the socket connections
        for (int portToTry : portsToCheck)
        {
            int sockFd = connectNonBlockingSocket(connAddr, portToTry);
            if (sockFd == -1)
            {
                TraceLog::info(__PRETTY_FUNCTION__) << __LINE__ << ": connect failed" << std::endl;
                continue;
            }

            epoll_event event {
                // EPOLLOUT happens even if the socket process is hung, likely because of the write buffer
                // EPOLLIN appears to correctly not happen if the process is hung (tested with SIGSTOP/ctrl-z)
                .events = EPOLLIN | EPOLLONESHOT,
                .data   = {.fd = sockFd}};
            if (epoll_ctl(epollFd, EPOLL_CTL_ADD, sockFd, &event) == -1)
            {
                TraceLog::error(__PRETTY_FUNCTION__) << __LINE__ << ": epoll failed: " << strerror(errno) << std::endl;
                close(sockFd);
                continue;
            }
            socketToPortMap.emplace(sockFd, portToTry);
        }

        std::vector<epoll_event> events;
        events.resize(socketToPortMap.size());
        auto startTime = std::chrono::steady_clock::now();
        // Use epoll to check on the sockets until we timeout
        while (!socketToPortMap.empty())
        {
            // Check for timeout
            auto elapsed = std::chrono::steady_clock::now() - startTime;
            if (std::chrono::duration_cast<std::chrono::milliseconds>(elapsed) >= timeout)
            {
                std::stringstream strm;
                for(auto & portData : socketToPortMap)
                    strm << " " << portData.second;

                TraceLog::info(__PRETTY_FUNCTION__) << __LINE__ << ": hit the timeout while waiting on ports:" << strm.str() << std::endl;
                try
                {
                    COSMOS_THROW(RuntimeError, "CapSocket::FindOpenPort() Socket error",
                                 ("timed out"));
                }
                catch (...)
                {
                    failedSockets.emplace_back(-1, std::current_exception());
                }
                break;
            }

            // Wait 100ms for an event
            int nfds = epoll_wait(epollFd, events.data(), events.size(), 100);
            if (nfds == -1)
            {
                if (errno == EINTR)
                    continue;

                TraceLog::error(__PRETTY_FUNCTION__) << __LINE__ << ": epoll_wait error: " << strerror(errno) << std::endl;
                COSMOS_THROW(RuntimeError, "CapSocket::FindOpenPort() Socket error",
                             ("epoll_wait error, " + ErrorData::getSysErrNumString(errno)));
            }

            if (nfds == 0)
                continue;

            for (int eventIt = 0; eventIt < nfds; eventIt++)
            {
                int  sockFd         = events[eventIt].data.fd;
                auto socketToPortIt = socketToPortMap.find(sockFd);
                // This should not happen, but protect against it anyway
                if (socketToPortIt == socketToPortMap.end())
                {
                    close(sockFd);
                    continue;
                }

                int port = socketToPortIt->second;

                // Check if the socket had an error, if not, set it blocking & return it
                int       err = 0;
                socklen_t len = sizeof(err);
                if (getsockopt(sockFd, SOL_SOCKET, SO_ERROR, &err, &len) == 0 && err == 0)
                {
                    // validate might block if the socket wasn't really ready
                    if (setSocketBlocking(sockFd))
                    {
                        TraceLog::info(__PRETTY_FUNCTION__) << __LINE__ << ": got EPOLLIN success event for port " << port << " : " << events[eventIt].events << std::endl;
                        potentialSockets.emplace_back(port, sockFd);
                        socketToPortMap.erase(socketToPortIt);
                    }
                }
                else
                {
                    TraceLog::info(__PRETTY_FUNCTION__) << __LINE__ << ": got EPOLLIN failed event for port " << port << " : " << events[eventIt].events << std::endl;
                    // Clean up the socket
                    socketToPortMap.erase(socketToPortIt);
                    close(sockFd);

                    // Track the error
                    try
                    {
                        COSMOS_THROW(RuntimeError, "CapSocket::FindOpenPort() Socket error",
                                     ("SO_ERROR error for port " + std::to_string(port) + ", " + ErrorData::getSysErrNumString(err)));
                    }
                    catch (...)
                    {
                        failedSockets.emplace_back(port, std::current_exception());
                    }
                }
            }
        }

        return ret;
    }

    TryCapPortsData TryCapPorts(std::string const& hname, std::vector<int> const& portsToTry, std::chrono::milliseconds const& timeout)
    {
        using namespace std::chrono_literals;

        TryCapPortsData ret {};

        if (portsToTry.empty())
            return ret;

        auto foundPortData = FindOpenPorts(hname, portsToTry, timeout);

        // Pre-fill the failed ports into the return structure
        for(auto & failed : foundPortData.failed)
        {
            ret.failed.push_back({
                .port = failed.port,
                .exception = failed.exception
            });
        }

        TraceLog::info(__PRETTY_FUNCTION__) << __LINE__ << ": checking " << portsToTry.size() << " ports, found " << foundPortData.open.size() << " open ports, and " << foundPortData.failed.size() << " failed ports" << std::endl;

        // If no open ports were found, return the failed ones
        if (foundPortData.open.empty())
            return ret;

        struct CapSockRevData
        {
            Cosmos::CapCommunicator::SocketPtr socket;
            std::string linkRevision;
        };

        std::vector<std::pair<PortAndSocket, std::future<CapSockRevData>>> socketTests;

        // Spawn a thread per-socket to test
        for(auto & portSockPair : foundPortData.open)
        {
            socketTests.emplace_back(std::move(portSockPair),
                std::async(std::launch::async, [port = portSockPair.port, sock = portSockPair.sock]() {
                    Cosmos::CapCommunicator::SocketPtr ptr = new Cosmos::CapCommunicator::Socket(sock);
                    std::string linkRevision = ptr->linkRev();
                    TraceLog::info(__PRETTY_FUNCTION__) << __LINE__ << ": link revisision for port " << port << ": " << linkRevision << std::endl;
                    return CapSockRevData { .socket = std::move(ptr), .linkRevision = linkRevision };
                })
            );
        }

        // We'll test all the sockets at once in threads and timeout after timeout
        // There's no existing std:: mechanism to wait on multiple futures all at once, so we'll wait on each for 10ms
        auto endTime = std::chrono::steady_clock::now() + timeout;
        while(!socketTests.empty() && std::chrono::steady_clock::now() < endTime)
        {
            for(auto it = socketTests.begin(); it != socketTests.end(); )
            {
                auto & test = *it;
                if (test.second.wait_for(10ms) == std::future_status::ready)
                {
                    auto data = std::move(test);
                    it = socketTests.erase(it);

                    PortAndSocket sockData = std::move(data.first);
                    int port = sockData.port;

                    try
                    {
                        auto capData = data.second.get();
                        // Claim ownership of the sockfd so we don't close it
                        sockData.take();
                        ret.open.push_back({
                            .socket = std::move(capData.socket),
                            .linkRevision = std::move(capData.linkRevision),
                            .port = port,
                        });
                    }
                    catch (...)
                    {
                        if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
                            throw;                           // Doing anything other than to continue the throw will trigger a process abort.

                        TraceLog::info(__PRETTY_FUNCTION__) << __LINE__ << ": failed to get link revision from port " << port << std::endl;
                        ret.failed.push_back({
                            .port = port,
                            .exception = std::current_exception(),
                        });
                    }
                } 
                else
                {
                    ++it;
                }
            }
        }

        // Close any that timed out
        for(auto & test : socketTests)
        {
            // Close the socket to trigger any connect/read/write to cancel
            close(test.first.sock);
            int port = test.first.port;
            // Clear the sock data
            test.first.take();
            // Wait for the future to finish
            test.second.wait();
            TraceLog::info(__PRETTY_FUNCTION__) << __LINE__ << ": link revision request timed out " << port << std::endl;
            try
            {
                COSMOS_THROW(Cosmos::RuntimeError, "CapSocket::TryCapSockets() Socket error",
                    ("Timed out connecting to  " + hname + ":" + std::to_string(test.first.port)));
            }
            catch(...)
            {
                ret.failed.push_back({
                    .port = port,
                    .exception = std::current_exception()
                });
            }
        }

        return ret;
    }

    std::optional<CapSocketAndLinkRevision> FindBestCapSocket(std::vector<CapSocketAndLinkRevision> const& sockets)
    {
        const auto& baseBuildRevision = Cosmos::CapCommunicator::buildRevision();
        // Store the best socket found
        std::optional<CapSocketAndLinkRevision> bestCapSocket;

        std::string bestRevision;
        for(auto & capSocket : sockets)
        {
            if (capSocket.linkRevision == baseBuildRevision)
            {
                bestCapSocket = capSocket;
                break;
            }

            if (!bestCapSocket)
            {
                bestRevision = capSocket.linkRevision;
                bestCapSocket = capSocket;
                continue;
            }

            if (
                (
                   (capSocket.linkRevision < baseBuildRevision)
                && (capSocket.linkRevision > bestRevision)
                )
                || (
                       (capSocket.linkRevision > baseBuildRevision)
                    && (capSocket.linkRevision < bestRevision)
                    )
                )
            {
                bestRevision = capSocket.linkRevision;
                bestCapSocket = capSocket;
            }
        }

        return bestCapSocket;
    }
}
