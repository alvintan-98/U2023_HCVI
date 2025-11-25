#ifndef RAPIDJSON_HAS_STDSTRING
#define RAPIDJSON_HAS_STDSTRING 1
#endif

#include <iostream>
#include <sstream>
#include <thread>
#include <functional>
#include <mutex>
#include <pthread.h>

#include <rapidjson/writer.h>
#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/prettywriter.h>

#include <boost/atomic.hpp>
#include <boost/asio.hpp>
#include <boost/bind/bind.hpp>
#include <boost/utility/string_view.hpp>
#include <boost/lexical_cast.hpp>

#include "jsonrpc.h"
#include "process.h"

namespace stgcore { namespace LSP {

    struct JSONRPCProcess::Data
    {
        Data()
            : run {true}
            , outStrand {io_service}
            , inStrand {io_service}
            , errStrand {io_service}
        {
            outBuff.prepare(8192);
            errBuff.prepare(8192);
        }

        ~Data()
        {
            io_service.stop();
            for (auto& thread : threads)
                thread.join();
            child.reset();
        }

        void open(std::vector<std::string> const& args)
        {
            child.reset(new Streams(args, io_service));

            auto& out = child->out;
            auto& err = child->err;

            // Read up until end of header ( Content-Length: XYZ\r\n\r\n )
            boost::asio::async_read_until(out,
                                          outBuff,
                                          "\r\n\r\n",
                                          outStrand.wrap(boost::bind(&JSONRPCProcess::Data::handlerOut,
                                                                     this,
                                                                     boost::asio::placeholders::error,
                                                                     boost::asio::placeholders::bytes_transferred)));

            // Read stderr for debug info
            boost::asio::async_read_until(err,
                                          errBuff,
                                          "\n",
                                          errStrand.wrap(boost::bind(&JSONRPCProcess::Data::handlerErr,
                                                                     this,
                                                                     boost::asio::placeholders::error,
                                                                     boost::asio::placeholders::bytes_transferred)));

            for (auto& thread : threads)
                thread = std::thread([this]() {
                    pthread_setname_np(pthread_self(), "jsonrpc thread");
                    io_service.run();
                });
        }

        void eof()
        {
            std::function<void()> func;
            {
                std::lock_guard<std::mutex> lock {mtx};
                if (eofCallback)
                    func = eofCallback;
            }

            if (func)
                func();
            eofCallback = {};
            io_service.stop();
        }

        void handlerOut(const boost::system::error_code& error, std::size_t bytes)
        {
            if (error == boost::asio::error::eof)
            {
                eof();
                return;
            }
            boost::string_view line(
                boost::asio::buffer_cast<const char*>(outBuff.data()),
                bytes);

            boost::string_view key {"Content-Length: "};

            auto pos = line.find(key);

            // TODO: Handle unexpected error
            if (pos == std::string::npos)
            {
                std::cout << "\n\nERROR!: " << error << ", " << bytes << ", " << line << "\n\n";
                return;
            }

            line = line.substr(pos + key.size());
            pos  = line.find("\r\n");
            if (pos == std::string::npos)
                pos = line.size();
            line = line.substr(0, pos);

            auto contentBytes = boost::lexical_cast<size_t>(line.substr(0, pos));
            outBuff.consume(bytes);

            auto remaining     = outBuff.size();
            auto transferBytes = remaining >= contentBytes ? 0 : contentBytes - remaining;

            // Read until we have the correct number of bytes:
            auto& out = child->out;
            boost::asio::async_read(
                out,
                outBuff,
                boost::asio::transfer_exactly(transferBytes),
                outStrand.wrap(boost::bind(&JSONRPCProcess::Data::handleOutContent,
                                           this,
                                           contentBytes,
                                           boost::asio::placeholders::error,
                                           boost::asio::placeholders::bytes_transferred)));
        }

        void handleOutContent(size_t contentBytes, const boost::system::error_code& error, std::size_t bytes)
        {
            decltype(stdoutCallback) func;
            {
                std::lock_guard<std::mutex> lock {mtx};
                func = stdoutCallback;
            }

            if (func)
            {
                boost::string_view line(
                    boost::asio::buffer_cast<const char*>(outBuff.data()),
                    contentBytes);

                try
                {
                    func(line);
                }
                catch (...)
                {
                }
            }

            // Consume the entire buffer
            outBuff.consume(contentBytes);

            // Wait for next response header:
            auto& out = child->out;
            boost::asio::async_read_until(out,
                                          outBuff,
                                          "\r\n\r\n",
                                          outStrand.wrap(boost::bind(&JSONRPCProcess::Data::handlerOut,
                                                                     this,
                                                                     boost::asio::placeholders::error,
                                                                     boost::asio::placeholders::bytes_transferred)));
        }

        void handlerErr(const boost::system::error_code& error, std::size_t bytes)
        {
            if (error == boost::asio::error::eof)
            {
                eof();
                return;
            }
            decltype(stderrCallback) func;
            {
                std::lock_guard<std::mutex> lock {mtx};
                func = stderrCallback;
            }
            if (func)
            {
                boost::string_view line(
                    boost::asio::buffer_cast<const char*>(errBuff.data()),
                    bytes);
                func(line);
            }

            // Consume what we've used:
            errBuff.consume(bytes);

            // Continue reading stderr:
            auto& err = child->err;
            boost::asio::async_read_until(err,
                                          errBuff,
                                          "\n",
                                          errStrand.wrap(boost::bind(&JSONRPCProcess::Data::handlerErr,
                                                                     this,
                                                                     boost::asio::placeholders::error,
                                                                     boost::asio::placeholders::bytes_transferred)));
        }

        void handlerIn(const boost::system::error_code& error, std::size_t length)
        {
            if (error == boost::asio::error::eof)
            {
                eof();
                return;
            }

            ::fsync(child->stdin());
            std::cout << "Finish write" << std::endl;
        }

        void write(boost::string_view const& payload)
        {
            if (!child)
                return;

            std::stringstream strm;
            strm << "Content-Length: " << (payload.size() + 2) << "\r\n\r\n";
            strm << payload;
            strm << "\r\n";

            io_service.post(inStrand.wrap([str = strm.str(), this]() {
                boost::asio::write(child->in, boost::asio::buffer(str));
            }));
        }

        // We want the stream_descriptors to have the same lifetime as the child file descriptors
        struct Streams : Process
        {
            Streams(std::vector<std::string> const& args, boost::asio::io_service& io_service)
                : Process(args)
                , in {io_service, ::dup(stdin())}
                , out {io_service, ::dup(stdout())}
                , err {io_service, ::dup(stderr())}
            {
            }
            boost::asio::posix::stream_descriptor in, out, err;
        };

        std::thread              threads[3];
        boost::atomic<bool>      run;
        std::unique_ptr<Streams> child;

        boost::asio::io_service         io_service;
        boost::asio::io_service::strand outStrand, inStrand, errStrand;
        boost::asio::streambuf          outBuff, errBuff;


        std::mutex                                     mtx;
        std::function<void(boost::string_view const&)> stdoutCallback;
        std::function<void(boost::string_view const&)> stderrCallback;
        std::function<void()>                          eofCallback;
    };

    JSONRPCProcess::JSONRPCProcess(std::vector<std::string> const& args)
        : data(new JSONRPCProcess::Data {})
    {
        auto& ref = *data;
        ref.open(args);
    }

    JSONRPCProcess::~JSONRPCProcess()
    {
        data.reset();
    }

    void JSONRPCProcess::wait() const
    {
        for (auto& thread : data->threads)
            thread.join();
    }


    void JSONRPCProcess::setStdoutCallback(std::function<void(boost::string_view const&)>&& callback)
    {
        std::lock_guard<std::mutex> lock {data->mtx};
        data->stdoutCallback = std::move(callback);
    }

    void JSONRPCProcess::setStderrCallback(std::function<void(boost::string_view const&)>&& callback)
    {
        std::lock_guard<std::mutex> lock {data->mtx};
        data->stderrCallback = std::move(callback);
    }

    void JSONRPCProcess::setEOFCallback(std::function<void()>&& callback)
    {
        std::lock_guard<std::mutex> lock {data->mtx};
        data->eofCallback = std::move(callback);
    }

    void JSONRPCProcess::write(boost::string_view const& payload)
    {
        data->write(payload);
    }

    boost::asio::io_service& JSONRPCProcess::io() const
    {
        return data->io_service;
    }
}}
