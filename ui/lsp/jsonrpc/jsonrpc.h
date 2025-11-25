#pragma once

#include <memory>
#include <string>
#include <vector>
#include <functional>
#include <boost/utility/string_view.hpp>
#include <boost/asio/io_service.hpp>

#pragma GCC visibility push(default)
namespace stgcore { namespace LSP {

    class JSONRPCProcess
    {
    public:
        JSONRPCProcess(std::vector<std::string> const& args);
        ~JSONRPCProcess();

        // Wait until the client goes away
        void wait() const;

        // Called when \r\n\r\n seen on stdout
        void setStdoutCallback(std::function<void(boost::string_view const&)>&&);
        // Called when \n seen on stderr
        void setStderrCallback(std::function<void(boost::string_view const&)>&&);
        // Called once if the process IO streams get EOF (ie. the child process exits or becomes invalid)
        void setEOFCallback(std::function<void()>&&);
        void write(boost::string_view const&);

        boost::asio::io_service& io() const;

    private:
        struct Data;
        std::unique_ptr<Data> data;
    };

}}
#pragma GCC visibility pop
