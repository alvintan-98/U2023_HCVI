#pragma once
#define RAPIDJSON_HAS_STDSTRING 1
#include <rapidjson/prettywriter.h>
#include <rapidjson/stringbuffer.h>
#include <functional>

#include "methods.h"
#include "reader.h"
#include "writer.h"
#include "servers.h"

#pragma GCC visibility push(default)
namespace stgcore { namespace LSP {
    // See methods.h for the available types of requests and notifications LSP supports.
    // The Params type defines the inputs to the request (ie. request.params)
    // The Result type defines the response from the request.
    // These may be missing or void. Use the correct wrapper type below depending
    // on their availability.

    // A request represents a message with a reply.
    // A request may have parameters (See WithParams below)
    // The reply may be void (See WithVoidResult below)
    // Choose the right one based on the method you want to send.
    // For example, InitializeRequest has both params and a result,
    // so use RequestWithParams.
    // ie: RequestWithParams<InitializeRequest> request {};
    // ...
    // protocol.Request(request);
    template <class T>
    struct Request
    {
        using Result = typename T::Result;
        std::function<void(Optional<Result>&& result, Optional<ResponseErrorLiteral>&& error)> results;
    };

    template <class T>
    struct RequestWithParams : Request<T>
    {
        using Params = typename T::Params;
        Params params;
    };

    template <class T>
    struct RequestWithVoidResult
    {
        std::function<void(Optional<ResponseErrorLiteral>&& error)> results;
    };

    template <class T>
    struct RequestWithParamsAndVoidResult
    {
        using Params = typename T::Params;
        Params params;
    };

    // Notifications are like a request but do not have a reply message
    // As such, the only variant is WithParams.
    template <class T>
    struct Notification
    {
    };

    template <class T>
    struct NotificationWithParams
    {
        using Params = typename T::Params;
        Params params;
    };


    // Notification callbacks are for when the server sends a notification to the client
    // This callback may or may not have parameters.
    template <class T>
    struct NotificationCallback
    {
        std::function<void()> results;
    };

    template <class T>
    struct NotificationCallbackWithParams
    {
        using Params = typename T::Params;
        std::function<void(Optional<Params>&&)> results;
    };

    // The main LSP protocol object
    // It starts the passed in cmd and talks to/from it.
    // It handles converting data to/from JSON.
    struct Protocol
    {
        // Debug log provider
        enum class DebugMessageType
        {
            STDIN,   // Sent to LSP server
            STDOUT,  // Received from LSP server on stdout
            STDERR,  // Received from LSP server on stderr
            INTERNAL // Other internal errors/messages
        };
        using DebugCallbackType = std::function<void(Protocol::DebugMessageType type, boost::string_view const&)>;
        using IndexingEventCallbackType = std::function<void(const bool done, const std::string& file)>;

        // cmd should be the command name + list of args, one per vector element
        // ie. { "/path/to/clangd", "arg1", "arg2" }
        // Second arg is an optional callback for debug messages
        // This can be set later but messages at start will be lost.
        // TODO: Remove SetDebugCallback and just use the constructor version
        Protocol(std::vector<std::string> const& cmd = getDefaultArgs(), IndexingEventCallbackType&& indexingEventCallback = {}, DebugCallbackType&& debugCallback = {});
        ~Protocol();

        // Requests
        // Example:
        /*
            RequestWithParams<InitializeRequest> data {};
            data.params.rootUri   = "file:///vobs/ui/lsp";
            data.params.processId = getpid();
            data.results          = [](Optional<InitializeRequest::Result>&& data, Optional<ResponseErrorLiteral>&& errors) {
                std::cout << "Got initialized response\n";
                if (data)
                    Debug(*data);
                if (errors)
                    Debug(*errors);
            };
            protocol.Request(std::move(data));
        */

        // Send a request to the server
        template <class T>
        void Request(Request<T>&& data);

        // Send a request with parameters
        template <class T>
        void Request(RequestWithParams<T>&& data);

        // Send a request with a void result (ie. a reply but no data)
        template <class T>
        void Request(RequestWithVoidResult<T>&& data);

        // Send a request with parameters and a void result
        template <class T>
        void Request(RequestWithParamsAndVoidResult<T>&& data);


        // Notifications
        // Example:
        /*
            Notification<InitializedNotification> data {};
            protocol.Notify(std::move(data));
        */

        // Send a notification to the server
        template <class T>
        void Notify(Notification<T>&& data);

        // Send a notification to the server with parameters
        template <class T>
        void Notify(NotificationWithParams<T>&& data);


        // Notification listen callbacks

        // Listen to notifications from the server
        template <class T>
        void Listen(NotificationCallback<T>&& data);

        // Listen to notifications from the server where the notification has parameters.
        template <class T>
        void Listen(NotificationCallbackWithParams<T>&& data);

        // Set a callback that'll be called for debugging LSP messages
        // For example:
        /*
                protocol.SetDebugCallback([](Protocol::DebugMessageType type, boost::string_view const& payload) {
                switch (type)
                {
                case Protocol::DebugMessageType::STDIN:
                    std::cout << "[ --> LSP]: ";
                    break;
                case Protocol::DebugMessageType::STDERR:
                    std::cout << "[ <-- LSP]! ";
                    break;
                case Protocol::DebugMessageType::STDOUT:
                    std::cout << "[ <-- LSP]: ";
                    break;
                case Protocol::DebugMessageType::INTERNAL:
                    std::cout << "[INTERNAL]: ";
                    break;
                }
                std::cout << payload << "\n";
            });
        */
        void SetDebugCallback(std::function<void(DebugMessageType type, boost::string_view const&)>&& callback);
        void SetIndexingEventCallback(std::function<void(const bool done, const std::string& file)>&& callback);


    private:
        using Writer                   = rapidjson::PrettyWriter<rapidjson::StringBuffer>;
        using CallbackType             = std::function<void(rapidjson::Document const&)>;
        using NotificationCallbackType = std::function<void(NotificationMessage&)>;
        using RequestCallbackType      = std::function<void(ResponseMessage&)>;

        // These takes in callbacks to allows most the code to be outlined in the cpp file.
        // Callbacks are used for doing the type-specific JSON conversions in the inlines below.
        void SendRequest(boost::string_view const& method, std::function<void(Writer&)>&& writeParams, RequestCallbackType&& callback);
        void SendNotification(boost::string_view const& method, std::function<void(Writer&)>&& writeParams);
        void SendPayload(boost::string_view const& payload);
        void AddNotificationListener(boost::string_view const& method, NotificationCallbackType&& callback);
        void AddProgressListener(ProgressToken const& token, CallbackType&& callback);

        struct Data;
        std::unique_ptr<Data> data;
    };

    // Implementation details below.

    // Send a request to the server
    template <class T>
    inline void Protocol::Request(LSP::Request<T>&& data)
    {
        // Lambda is used to hand the templated generic data
        // to the outlined function
        SendRequest(
            T::method(),
            // This request has no parameters, so the callback to fill it in can be empty:
            [](Writer& writer) {},
            // The callback to parse the JSON back into a c++ data struct
            // then call the user callback:
            [cb = std::move(data.results)](ResponseMessage& msg) {
                if (!cb)
                    return;

                Optional<typename T::Result> result {};
                if (msg.result)
                    result = Read<typename T::Result>(*msg.result);
                cb(std::move(result), std::move(msg.error));
            });
    }

    template <class T>
    inline void Protocol::Request(RequestWithParams<T>&& data)
    {
        // Lambda is used to hand the templated generic data
        // to the outlined function
        SendRequest(
            T::method(),
            // Convert the input params to JSON:
            [&](Writer& writer) {
                writer.Key("params");
                Write(writer, data.params);
            },
            // The callback to parse the JSON back into a c++ data struct
            // then call the user callback:
            [cb = std::move(data.results)](ResponseMessage& msg) {
                if (!cb)
                    return;

                Optional<typename T::Result> result {};
                if (msg.result)
                    result = Read<typename T::Result>(*msg.result);
                cb(std::move(result), std::move(msg.error));
            });
    }

    template <class T>
    inline void Protocol::Request(RequestWithVoidResult<T>&& data)
    {
        // Lambda is used to hand the templated generic data
        // to the outlined function
        SendRequest(
            T::method(),
            // This request has no parameters, so the callback to fill it in can be empty:
            [](Writer& writer) {},
            // No result to parse, so just pass along the error back to the caller:
            [cb = std::move(data.results)](ResponseMessage& msg) {
                if (!cb)
                    return;
                cb(std::move(msg.error));
            });
    }

    template <class T>
    inline void Protocol::Request(RequestWithParamsAndVoidResult<T>&& data)
    {
        // Lambda is used to hand the templated generic data
        // to the outlined function
        SendRequest(
            T::method(),
            // Convert the input params to JSON:
            [&](Writer& writer) {
                writer.Key("params");
                Write(writer, data.params);
            },
            // No result to parse, so just pass along the error back to the caller:
            [cb = std::move(data.results)](ResponseMessage& msg) {
                if (!cb)
                    return;
                cb(std::move(msg.error));
            });
    }

    // Send a notification to the server
    template <class T>
    inline void Protocol::Notify(Notification<T>&& data)
    {
        SendNotification(T::method(),
                         // This notification has no parameters, so the callback to fill it in can be empty:
                         [](Writer& writer) {});
    }

    // Send a notification to the server
    template <class T>
    inline void Protocol::Notify(NotificationWithParams<T>&& data)
    {
        // Lambda is used to hand the templated generic data
        // to the outlined function
        SendNotification(T::method(),
                         // Convert the input params to JSON:
                         [&](Writer& writer) {
                             writer.Key("params");
                             Write(writer, data.params);
                         });
    }

    // Listen to notifications from the server
    template <class T>
    inline void Protocol::Listen(NotificationCallback<T>&& data)
    {
        AddNotificationListener(T::method(), [data = std::move(data)](NotificationMessage const& msg) {
            data.results();
        });
    }

    // Listen to notifications from the server
    template <class T>
    inline void Protocol::Listen(NotificationCallbackWithParams<T>&& data)
    {
        AddNotificationListener(T::method(), [data = std::move(data)](NotificationMessage const& msg) {
            Optional<typename T::Params> params;
            if (msg.params)
                params = Read<typename T::Params>(*msg.params);

            data.results(std::move(params));
        });
    }
}}
#pragma GCC visibility pop
