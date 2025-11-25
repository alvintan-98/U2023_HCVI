#include "common.h"


namespace stgcore { namespace LSP {
    rapidjson::Value toJSON(ErrorCodes value)
    {
        rapidjson::Value ret;
        switch (value)
        {
        case ErrorCodes::ParseError: ret.SetInt(-32700); break;
        case ErrorCodes::InvalidRequest: ret.SetInt(-32600); break;
        case ErrorCodes::MethodNotFound: ret.SetInt(-32601); break;
        case ErrorCodes::InvalidParams: ret.SetInt(-32602); break;
        case ErrorCodes::InternalError: ret.SetInt(-32603); break;
        case ErrorCodes::serverErrorStart: ret.SetInt(-32099); break;
        case ErrorCodes::serverErrorEnd: ret.SetInt(-32000); break;
        case ErrorCodes::ServerNotInitialized: ret.SetInt(-32002); break;
        case ErrorCodes::UnknownErrorCode: ret.SetInt(-32001); break;
        case ErrorCodes::RequestCancelled: ret.SetInt(-32800); break;
        case ErrorCodes::ContentModified: ret.SetInt(-32801); break;
        case ErrorCodes::MessageWriteError: ret.SetInt(1); break;
        case ErrorCodes::MessageReadError: ret.SetInt(2); break;
        default: ret.SetNull();
        }
        return ret;
    }

    template <>
    ErrorCodes fromJSON<ErrorCodes>(rapidjson::Value const& doc)
    {
        static const std::map<int, ErrorCodes> map {
            {-32700, ErrorCodes::ParseError},
            {-32600, ErrorCodes::InvalidRequest},
            {-32601, ErrorCodes::MethodNotFound},
            {-32602, ErrorCodes::InvalidParams},
            {-32603, ErrorCodes::InternalError},
            {-32099, ErrorCodes::serverErrorStart},
            {-32000, ErrorCodes::serverErrorEnd},
            {-32002, ErrorCodes::ServerNotInitialized},
            {-32001, ErrorCodes::UnknownErrorCode},
            {-32800, ErrorCodes::RequestCancelled},
            {-32801, ErrorCodes::ContentModified},
            {1, ErrorCodes::MessageWriteError},
            {2, ErrorCodes::MessageReadError}};
        if (!doc.IsNumber())
            throw std::runtime_error("Unexpected JSON type. Expected number.");
        auto it = map.find(doc.GetInt());
        if (it == map.end())
            throw std::runtime_error("Unexpected JSON enum value.");
        return it->second;
    }
}}
