#pragma once
#include <vector>
#include <string>
#include <map>
#include <boost/optional.hpp>
#include <boost/variant.hpp>
#include <boost/fusion/tuple.hpp>
#include <boost/utility/string_view.hpp>

#define RAPIDJSON_HAS_STDSTRING 1
#include <rapidjson/document.h>

#pragma GCC visibility push(default)
namespace stgcore { namespace LSP {

    template <class T>
    T fromJSON(rapidjson::Value const& doc);

    template <class... T>
    struct Intersection : T...
    {
    };

    template <class... T>
    using Tuple = boost::fusion::tuple<T...>;

    template <class... T>
    using Union = boost::variant<T...>;

    template <class T>
    using Optional = boost::optional<T>;

    struct AdditionalProperties : std::map<std::string, rapidjson::Document>
    {
    };

    struct Undefined
    {
        bool operator<(Undefined const&) const { return false; }
    };

    struct Null
    {
        bool operator<(Null const&) const { return false; }
    };

    struct Never
    {
        bool operator<(Never const&) const { return false; }
    };

    struct StringLiteral
    {
        boost::string_view value;
    };

    enum class ErrorCodes
    {
        // Defined by JSON RPC
        ParseError           = -32700,
        InvalidRequest       = -32600,
        MethodNotFound       = -32601,
        InvalidParams        = -32602,
        InternalError        = -32603,
        serverErrorStart     = -32099,
        serverErrorEnd       = -32000,
        ServerNotInitialized = -32002,
        UnknownErrorCode     = -32001,

        // Defined by the protocol.
        RequestCancelled = -32800,
        ContentModified  = -32801,

        // Defined by VSCode library.
        MessageWriteError = 1,
        MessageReadError  = 2
    };

    rapidjson::Value toJSON(ErrorCodes value);
}}
#pragma GCC visibility pop
