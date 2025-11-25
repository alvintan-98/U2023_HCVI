#include "protocol.h"
#include "jsonrpc/jsonrpc.h"

#include <mutex>
#include <sstream>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <iostream>

namespace stgcore { namespace LSP {

    struct Protocol::Data
    {
        Data(std::vector<std::string> const& cmd, IndexingEventCallbackType && indexingEventCallback, Protocol::DebugCallbackType && debugCallback)
            : cmd {cmd}
        {
            setDebugCallback(std::move(debugCallback));
            setIndexingEventCallback(std::move(indexingEventCallback));

            rpc.reset(new JSONRPCProcess(cmd));

            rpc->setStdoutCallback([this](boost::string_view const& payload) {
                this->stdoutCallback(payload);
            });
            rpc->setStderrCallback([this](boost::string_view const& payload) {
                this->stderrCallback(payload);
            });
            rpc->setEOFCallback([this]() {
                this->eofCallback();
            });
        }

        struct WorkDoneProgressVisitor : public boost::static_visitor<void>
        {
             WorkDoneProgressVisitor(Data& data)
                : data(data)
            {
            }
            Data& data;
            void  operator()(WorkDoneProgressBegin const& msg) const
            {
                data.indexingEventCallback(false, "");
            }
            void  operator()(WorkDoneProgressReport const& msg) const
            {
                data.indexingEventCallback(false, msg.message.value());
            }
            void  operator()(WorkDoneProgressEnd const& msg) const
            {
                data.indexingEventCallback(true, "");
            }
        };

        struct MessageTypeVisitor : public boost::static_visitor<void>
        {
            MessageTypeVisitor(Data& data)
                : data(data)
            {
            }
            Data& data;

            
            void  operator()(RequestMessage const& msg) const
            {
                if (msg.method == "window/workDoneProgress/create")
                {
                    rapidjson::StringBuffer              s;
                    rapidjson::PrettyWriter<decltype(s)> writer {s};
                    writer.StartObject();
                    writer.Key("jsonrpc");
                    writer.String("2.0");
                    writer.Key("id");
                    writer.Int(0); 
                    writer.Key("result");
                    writer.Null();
                    writer.EndObject();
                    boost::string_view payload {s.GetString(), s.GetSize()};
                    data.rpc->write(payload);
                }

                data.debug(Protocol::DebugMessageType::INTERNAL, __PRETTY_FUNCTION__);
            }
            void operator()(ResponseMessage& msg) const
            {
                Protocol::RequestCallbackType func;

                {
                    std::lock_guard<std::mutex> lock {data.mtx};

                    auto it = data.responseListeners.find(msg.id);
                    if (it == data.responseListeners.end())
                        return;
                    func = std::move(it->second);
                    data.responseListeners.erase(it);
                    if (!func)
                        return;
                }

                func(msg);
            }
            void operator()(NotificationMessage& msg) const
            {
                if (msg.method == "$/progress")
                {
                    if (msg.params)
                    {

                        auto params = Read<ProgressParams>(msg.params.value());
                        
                        using ProgressValueType = Union<WorkDoneProgressBegin, WorkDoneProgressReport, WorkDoneProgressEnd>;
                        auto progress = Read<ProgressValueType>(params.value().value);
                        
                        if (!progress)
                        {
                            data.debug(Protocol::DebugMessageType::INTERNAL, "Could not parse progress message");
                            return;
                        }   
                        auto& message = *progress;
                        try
                        {
                            boost::apply_visitor(WorkDoneProgressVisitor {data}, message);
                        }
                        catch (std::exception& ex)
                        {
                            data.debug(Protocol::DebugMessageType::INTERNAL, ex.what());
                        }
                    }
                }
                // data.debug(Protocol::DebugMessageType::INTERNAL, __PRETTY_FUNCTION__);
            }
        };

        void stdoutCallback(boost::string_view const& payload)
        {
            debug(Protocol::DebugMessageType::STDOUT, payload);

            rapidjson::Document doc;
            doc.Parse(payload.data(), payload.size());

            if (!doc.IsObject())
                return;

            using MessageType = Union<RequestMessage, ResponseMessage, NotificationMessage>;
            auto messageOpt   = Read<MessageType>(doc);
            if (!messageOpt)
            {
                debug(Protocol::DebugMessageType::INTERNAL, "Could not parse last message");
                return;
            }

            auto& message = *messageOpt;
            try
            {
                boost::apply_visitor(MessageTypeVisitor {*this}, message);
            }
            catch (std::exception& ex)
            {
                debug(Protocol::DebugMessageType::INTERNAL, ex.what());
            }
        }

        void stderrCallback(boost::string_view const& payload)
        {
            debug(Protocol::DebugMessageType::STDERR, payload);
        }

        void eofCallback()
        {
        }

        void debug(Protocol::DebugMessageType type, boost::string_view msg) const
        {


            if (!debugCallback)
                return;

            if (msg.ends_with('\n'))
                msg.remove_suffix(1);
            debugCallback(type, msg);
        }

        void setDebugCallback(std::function<void(DebugMessageType type, boost::string_view const&)>&& callback)
        {
            debugCallback = callback;

            std::stringstream strm;
            strm << "Running LSP server:";
            for (auto& arg : cmd)
                strm << ' ' << arg;
            debug(Protocol::DebugMessageType::INTERNAL, strm.str());            
        }

        void setIndexingEventCallback(std::function<void(const bool done, const std::string& file)>&& callback)
        {
            indexingEventCallback = callback;
        }

        using RequestId = Union<int64_t, std::string, Null>;

        std::mutex mtx;

        std::vector<std::string>                                         cmd;
        Protocol::DebugCallbackType debugCallback;
        Protocol::IndexingEventCallbackType indexingEventCallback;
        std::unique_ptr<JSONRPCProcess>                                  rpc;
        std::map<boost::string_view, Protocol::NotificationCallbackType> notificationListeners;
        std::map<RequestId, Protocol::RequestCallbackType>               responseListeners;
        std::map<ProgressToken, Protocol::CallbackType>                  progressListeners;

    };

    Protocol::Protocol(std::vector<std::string> const& cmd, Protocol::IndexingEventCallbackType&& indexingEventCallback, Protocol::DebugCallbackType&& debugCallback)
        : data {new Data {cmd, std::move(indexingEventCallback),  std::move(debugCallback)}} 
    {
    }

    Protocol::~Protocol()
    {
    }

    void Protocol::SetDebugCallback(std::function<void(DebugMessageType type, boost::string_view const&)>&& callback)
    {
        std::unique_lock<std::mutex> lock {data->mtx};
        data->setDebugCallback(std::move(callback));
    }

    void Protocol::SetIndexingEventCallback(std::function<void(const bool done, const std::string& file)>&& callback)
    {
        std::unique_lock<std::mutex> lock {data->mtx};
        data->setIndexingEventCallback(std::move(callback));
    }

    void Protocol::SendPayload(boost::string_view const& payload)
    {
        std::unique_lock<std::mutex> lock {data->mtx};
        if (!data->rpc)
            return;

        data->debug(Protocol::DebugMessageType::STDIN, payload);
        data->rpc->write(payload);
    }

    void Protocol::AddNotificationListener(boost::string_view const& method, Protocol::NotificationCallbackType&& func)
    {
        std::lock_guard<std::mutex> lock {data->mtx};

        auto& listeners   = data->notificationListeners;
        listeners[method] = func;
    }

    void Protocol::AddProgressListener(ProgressToken const& token, Protocol::CallbackType&& func)
    {
        std::lock_guard<std::mutex> lock {data->mtx};

        auto& listeners  = data->progressListeners;
        listeners[token] = func;
    }

    void Protocol::SendRequest(boost::string_view const& method, std::function<void(Writer&)>&& func, Protocol::RequestCallbackType&& callback)
    {
        auto        uuid    = boost::uuids::random_generator {}();
        std::string uuidStr = boost::uuids::to_string(uuid);

        {
            std::lock_guard<std::mutex> lock {data->mtx};
            data->responseListeners[uuidStr] = std::move(callback);
        }

        rapidjson::StringBuffer              s;
        rapidjson::PrettyWriter<decltype(s)> writer {s};
        writer.StartObject();
        writer.Key("jsonrpc");
        writer.String("2.0");
        writer.Key("method");
        writer.String(method.data(), method.size());
        writer.Key("id");
        writer.String(uuidStr);
        func(writer);
        writer.EndObject();
        boost::string_view payload {s.GetString(), s.GetSize()};
        SendPayload(payload);
    }

    void Protocol::SendNotification(boost::string_view const& method, std::function<void(Writer&)>&& func)
    {
        rapidjson::StringBuffer              s;
        rapidjson::PrettyWriter<decltype(s)> writer {s};
        writer.StartObject();
        writer.Key("jsonrpc");
        writer.String("2.0");
        writer.Key("method");
        writer.String(method.data(), method.size());
        func(writer);
        writer.EndObject();
        boost::string_view payload {s.GetString(), s.GetSize()};
        SendPayload(payload);
    }
}}
