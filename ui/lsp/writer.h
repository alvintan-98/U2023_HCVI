#pragma once
#include "common.h"
#include "apply.h"
#include "convert.h"
#include <type_traits>
#include <set>
#include <boost/fusion/algorithm/iteration/for_each.hpp>

#pragma GCC visibility push(default)
namespace stgcore { namespace LSP {

    // Take a rapidjson writer or other compatible API
    // and write an LSP object to it
    template <class Writer, class T>
    void Write(Writer& writer, T const& var);

    // Internal visitor implementation
    namespace detail {
        template <class Writer>
        struct WriterVisitor
        {
            Writer& writer;
            // Keep track of properties we've seen to skip them if they're in AdditionalProperties
            std::set<boost::string_view> seenProperties;

            // Member of any type, forwards to the type of T
            template <class T>
            void operator()(boost::string_view name, T const& val)
            {
                seenProperties.insert(name);
                writer.Key(name.data(), name.size());
                operator()(val);
            }

            // Optional member
            template <class T>
            void operator()(boost::string_view name, Optional<T> const& val)
            {
                seenProperties.insert(name);
                if (!val)
                    return;
                operator()(name, *val);
            }

            // Additional properties
            void operator()(boost::string_view name, AdditionalProperties const& val)
            {
                for (auto& pair : val)
                {
                    if (seenProperties.count(pair.first))
                        continue;
                    writer.Key(pair.first);
                    operator()(pair.second);
                }
            }

            // Interface
            template <class T>
            typename std::enable_if<!std::is_enum<T>::value>::type operator()(T const& val)
            {
                static_assert(std::is_class<T>::value, "Expected struct");
                writer.StartObject();
                apply(val, *this);
                writer.EndObject();
            }

            // Enum
            template <class T>
            typename std::enable_if<std::is_enum<T>::value>::type operator()(T val)
            {
                rapidjson::Value v = toJSON(val);
                v.Accept(writer);
            }

            // Literal string, ie "create"
            void operator()(StringLiteral const& val)
            {
                writer.String(val.value.data(), val.value.size());
            }

            // Array
            template <class T>
            void operator()(std::vector<T> const& val)
            {
                writer.StartArray();
                for (auto& row : val)
                    operator()(row);
                writer.EndArray();
            }

            // Intersection, ie. x & y & z
            template <class... T>
            void operator()(Intersection<T...> const& val)
            {
                writer.StartObject();
                using swallow = int[];
                static_cast<void>(swallow {(apply(static_cast<T const&>(val), *this), 0)...});
                writer.EndObject();
            }

            // boost variant visitor for Union<>
            struct UnionVisitor : boost::static_visitor<void>
            {
                UnionVisitor(WriterVisitor& func)
                    : func(func)
                {
                }
                WriterVisitor& func;

                template <class T>
                void operator()(T const& val)
                {
                    func(val);
                }
            };

            // Union, ie. x | y | z
            template <class... T>
            void operator()(Union<T...> const& val)
            {
                UnionVisitor visitor {*this};
                boost::apply_visitor(std::ref(visitor), val);
            }

            // Tuple, ie. [string, string]
            template <class... T>
            void operator()(Tuple<T...> const& val)
            {
                writer.StartArray();
                boost::fusion::for_each(val, std::ref(*this));
                writer.EndArray();
            }

            // Map, ie. [key: string]: any
            template <class V>
            void operator()(std::map<std::string, V> const& val)
            {
                writer.StartObject();
                for (auto& pair : val)
                {
                    writer.Key(pair.first);
                    operator()(pair.second);
                }
                writer.EndObject();
            }

            // String
            void operator()(std::string const& val)
            {
                writer.String(val);
            }

            // Any
            void operator()(rapidjson::Document const& doc)
            {
                doc.Accept(writer);
            }

            // Number
            void operator()(int64_t val)
            {
                writer.Int64(val);
            }

            // Bool
            void operator()(bool val)
            {
                writer.Bool(val);
            }

            // Null
            void operator()(Null)
            {
                writer.Null();
            }

            // Never, shouldn't be used but may be referenced
            void operator()(Never)
            {
                writer.Null();
            }

            // Undefined
            void operator()(Undefined)
            {
                writer.Null();
            }
        };
    }

    template <class Writer, class T>
    void Write(Writer& writer, T const& var)
    {
        detail::WriterVisitor<Writer> v {writer};
        v(var);
    }
}}
#pragma GCC visibility pop
