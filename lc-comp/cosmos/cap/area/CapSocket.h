#pragma once
#include <string>
#include <vector>
#include <chrono>
#include <optional>

#include "CapCommunicator.h"

namespace LTXC::Cosmos::CapSocket {
    // Handles cleaning up of an open socket when it goes out of scope
    struct PortAndSocket
    {
        PortAndSocket(int port = -1, int sock = -1);
        PortAndSocket(PortAndSocket&&);
        // If we still own the data (ie. the sock is not -1), we'll close it.
        ~PortAndSocket();

        PortAndSocket& operator=(PortAndSocket&&);

        // Take ownership of the socket
        inline void take() { port = sock = -1; }

        int port;
        int sock;
    };

    struct FailedPort
    {
        int port;
        std::exception_ptr exception; // Can be re-thrown with std::rethrow_exception
    };

    struct FindOpenPortsData
    {
        // These ports were seen as 'EPOLLIN' from epoll
        std::vector<PortAndSocket> open;
        // These ports timed out or had some other type of error
        std::vector<FailedPort> failed;
    };

    // This can throw even if there are system errors / abort errors unrelated to the connect attempt
    // The output ports order may not match the order of the input ports
    FindOpenPortsData FindOpenPorts(std::string const& host, std::vector<int> const& ports, std::chrono::milliseconds const& timeout);

    struct CapSocketAndLinkRevision
    {
        Cosmos::CapCommunicator::SocketPtr socket = nullptr;
        std::string linkRevision;
        int port = -1;
    };

    struct TryCapPortsData
    {
        // These ports were able to get the link revision string using CapCommunicator
        std::vector<CapSocketAndLinkRevision> open;
        // These ports timed out or had some other type of error
        std::vector<FailedPort> failed;
    };
    // The output ports order may not match the order of the input ports
    // This timeout may potentially be double in total as it is used for FindOpenPorts as well.
    TryCapPortsData TryCapPorts(std::string const& hname, std::vector<int> const& ports, std::chrono::milliseconds const& timeout);

    std::optional<CapSocketAndLinkRevision> FindBestCapSocket(std::vector<CapSocketAndLinkRevision> const& sockets);
}
