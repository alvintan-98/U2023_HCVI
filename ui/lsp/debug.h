#pragma once

#define RAPIDJSON_HAS_STDSTRING 1
#include <rapidjson/prettywriter.h>
#include <rapidjson/stringbuffer.h>

#include <boost/type_index.hpp>
#include <iostream>

#include "writer.h"

#pragma GCC visibility push(default)
namespace stgcore { namespace LSP {
    template <class T>
    void Debug(T const& var, std::ostream& strm = std::cout)
    {
        rapidjson::StringBuffer buff;

        rapidjson::PrettyWriter<rapidjson::StringBuffer> writer {buff};

        Write(writer, var);

        strm << boost::typeindex::type_id<T>().pretty_name() << ":\n";
        strm << buff.GetString() << "\n";
    }
}}
#pragma GCC visibility pop
