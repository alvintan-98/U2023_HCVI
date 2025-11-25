#pragma once
/*
This header provides a mechanism to convert UIPC structs into JSON strings
It relies on the generated traits of the idlc compiler to do so
Specifically, the visitor trait (apply())
It uses rapidjson to write the JSON string then converts it to a std::string
Enums come through as their string name
Unknown types come through as a string "Unknown type"
*/

#ifndef RAPIDJSON_HAS_STDSTRING
#define RAPIDJSON_HAS_STDSTRING 1
#endif

#include <type_traits>
#include <string>
#include <vector>

#include "rapidjson/document.h"
#include "rapidjson/writer.h"

namespace LTXC::Uipc::JSON {
    namespace detail {
        struct Visitor
        {
            inline void writeIntegral(rapidjson::Writer<rapidjson::StringBuffer>& w, bool b) { w.Bool(b); }
            inline void writeIntegral(rapidjson::Writer<rapidjson::StringBuffer>& w, int b) { w.Int(b); }
            inline void writeIntegral(rapidjson::Writer<rapidjson::StringBuffer>& w, unsigned b) { w.Uint(b); }
            inline void writeIntegral(rapidjson::Writer<rapidjson::StringBuffer>& w, int64_t b) { w.Int64(b); }
            inline void writeIntegral(rapidjson::Writer<rapidjson::StringBuffer>& w, uint64_t b) { w.Uint64(b); }
            inline void writeIntegral(rapidjson::Writer<rapidjson::StringBuffer>& w, double b) { w.Double(b); }

            template <class T>
            inline void operator()(const char* name, T const& member)
            {
                if (name != nullptr)
                    writer.Key(name);

                if constexpr (std::is_integral<T>::value)
                    writeIntegral(writer, member);
                else if constexpr (std::is_same<T, std::string>::value)
                    writer.String(member);
                else if constexpr (LTXC::Uipc::traits<T>::value)
                {
                    if constexpr (std::is_enum<T>::value)
                    {
                        const char* name = LTXC::Uipc::traits<T>::names[static_cast<size_t>(member)];
                        writer.String(name, strlen(name));
                    }
                    if constexpr (std::is_class<T>::value)
                    {
                        writer.StartObject();
                        Visitor visitor {writer};
                        LTXC::Uipc::traits<T>::apply(member, visitor);
                        writer.EndObject();
                    }
                }
                else
                {
                    writer.String(std::string("Unknown type"));
                }
            }
            template <class T>
            inline void operator()(const char* name, std::vector<T> const& member)
            {
                writer.Key(name);
                writer.StartArray();
                for (auto&& val : member)
                {
                    operator()(nullptr, val);
                }
                writer.EndArray();
            }
            rapidjson::Writer<rapidjson::StringBuffer>& writer;
        };

        template <class T>
        inline rapidjson::StringBuffer write(T const& data)
        {
            rapidjson::StringBuffer                    s;
            rapidjson::Writer<rapidjson::StringBuffer> writer(s);

            writer.StartObject();
            Visitor visit {writer};
            LTXC::Uipc::traits<T>::apply(data, visit);
            writer.EndObject();

            return s;
        }
    }

    template <class T>
    inline std::string ToJSON(T const& data)
    {
        return detail::write(data).GetString();
    }
}
