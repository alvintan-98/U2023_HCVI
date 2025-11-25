#pragma once
#include "common.h"
#include "apply.h"
#include "convert.h"
#include <type_traits>
#include <boost/fusion/algorithm/iteration/for_each.hpp>
#include <boost/mpl/for_each.hpp>
#include <set>

#pragma GCC visibility push(default)
namespace stgcore { namespace LSP {

    // Take a rapidjson document and reads a specific object from it
    template <class T>
    Optional<T> Read(rapidjson::Document const& reader);

    // Internal visitor implementation
    namespace detail {
        struct ReaderVisitor
        {
            ReaderVisitor(rapidjson::Value const& doc)
                : doc(doc)
                , status(true)
            {
            }

            rapidjson::Value const& doc;
            bool                    status;
            // Keep track of properties we've seen to skip them if they're in AdditionalProperties
            std::set<boost::string_view> seenProperties;

            // Member of any type, forwards to the type of T
            template <class T>
            void operator()(boost::string_view name, T& val)
            {
                if (!doc.IsObject())
                {
                    status = false;
                    return;
                }
                seenProperties.insert(name);
                auto it = doc.FindMember(name.data());
                if (it != doc.MemberEnd())
                {
                    auto&               member = *it;
                    rapidjson::Document memberDoc;
                    memberDoc.CopyFrom(member.value, memberDoc.GetAllocator());
                    ReaderVisitor visitor {memberDoc};
                    visitor(val);
                    status &= visitor.status;
                }
                else
                    status = false;
            }

            // Optional member
            template <class T>
            void operator()(boost::string_view name, Optional<T>& val)
            {
                if (!doc.IsObject())
                {
                    status = false;
                    return;
                }
                seenProperties.insert(name);
                auto it = doc.FindMember(name.data());
                if (it != doc.MemberEnd())
                {
                    auto&               member = *it;
                    rapidjson::Document memberDoc;
                    memberDoc.CopyFrom(member.value, memberDoc.GetAllocator());
                    ReaderVisitor visitor {memberDoc};
                    val = T {};
                    visitor(*val);
                }
                else
                    val = Optional<T> {};
            }

            // Optional member
            void operator()(boost::string_view name, AdditionalProperties& val)
            {
                if (!doc.IsObject())
                {
                    status = false;
                    return;
                }

                auto obj = doc.GetObject();
                for (auto& member : obj)
                {
                    if (!member.name.IsString())
                        continue;
                    std::string name = member.name.GetString();
                    if (seenProperties.count(name))
                        continue;
                    auto& entry = val[name];
                    entry.CopyFrom(member.value, entry.GetAllocator());
                }
            }

            // Interface
            template <class T>
            typename std::enable_if<!std::is_enum<T>::value>::type operator()(T& val)
            {
                static_assert(std::is_class<T>::value, "Expected struct");
                apply(val, *this);
            }

            // Enum
            template <class T>
            typename std::enable_if<std::is_enum<T>::value>::type operator()(T& val)
            {
                try
                {
                    val = fromJSON<T>(doc);
                }
                catch (std::exception&)
                {
                    status = false;
                }
            }

            // Literal string, ie "create"
            void operator()(StringLiteral& val)
            {
                if (!doc.IsString())
                {
                    status = false;
                    return;
                }

                boost::string_view str {doc.GetString(), doc.GetStringLength()};
                if (val.value == str)
                    return;

                status = false;
            }

            // Array
            template <class T>
            void operator()(std::vector<T>& val)
            {
                if (!doc.IsArray())
                {
                    status = false;
                    return;
                }

                for (auto& row : doc.GetArray())
                {
                    ReaderVisitor visitor {row};
                    T             rowVal {};
                    visitor(rowVal);
                    status &= visitor.status;
                    val.push_back(std::move(rowVal));
                }
            }

            // Intersection, ie. x & y & z
            template <class... T>
            void operator()(Intersection<T...>& val)
            {
                using swallow = int[];
                static_cast<void>(swallow {(apply(static_cast<T&>(val), *this), 0)...});
            }

            // Iterates over all the types for the Union<> and tries each one.
            // First one that works is used.
            template <class U>
            struct UnionVisitor
            {
                U&                      val;
                rapidjson::Value const& doc;
                bool                    status;

                template <class T>
                void operator()(T const&)
                {
                    if (status)
                        return;
                    T             temp;
                    ReaderVisitor v {doc};
                    v(temp);
                    if (v.status)
                    {
                        val    = std::move(temp);
                        status = true;
                    }
                }
            };

            // Union, ie. x | y | z
            template <class... T>
            void operator()(Union<T...>& val)
            {
                UnionVisitor<decltype(val)> v {val, doc, false};
                boost::mpl::for_each<typename Union<T...>::types>(boost::ref(v));
                status &= v.status;
            }

            struct TupleVisitor
            {
                template <class T>
                void operator()(T& val)
                {
                    if (it == end)
                        return;
                    rapidjson::Value const& row = *it;

                    ReaderVisitor visitor {row};
                    visitor(val);

                    ++it;
                }
                rapidjson::Value::ConstArray::ConstValueIterator it, end;
            };

            // Tuple, ie. [string, string]
            template <class... T>
            void operator()(Tuple<T...>& val)
            {
                if (!doc.IsArray())
                {
                    status = false;
                    return;
                }

                auto arr = doc.GetArray();
                if (arr.Size() == sizeof...(T))
                {
                    TupleVisitor visitor {arr.Begin(), arr.End()};
                    boost::fusion::for_each(val, std::ref(visitor));
                }
            }


            // Map, ie. [key: string]: any
            void operator()(std::map<std::string, rapidjson::Document>& val)
            {
                if (!doc.IsObject())
                {
                    status = false;
                    return;
                }

                auto obj = doc.GetObject();
                for (auto& member : obj)
                {
                    if (!member.name.IsString())
                        continue;
                    auto& entry = val[member.name.GetString()];
                    entry.CopyFrom(member.value, entry.GetAllocator());
                }
            }

            // String
            void operator()(std::string& val)
            {
                if (!doc.IsString())
                {
                    status = false;
                    return;
                }

                val = doc.GetString();
            }

            // Any
            void operator()(rapidjson::Document& val)
            {
                val.CopyFrom(doc, val.GetAllocator());
            }

            // Number
            void operator()(int64_t& val)
            {
                if (!doc.IsInt64())
                {
                    status = false;
                    return;
                }

                val = doc.GetInt64();
            }

            // Bool
            void operator()(bool& val)
            {
                if (!doc.IsBool())
                {
                    status = false;
                    return;
                }
                val = doc.GetBool();
            }

            // Null
            void operator()(Null)
            {
                if (!doc.IsNull())
                    status = false;
            }

            // Never, shouldn't be used but may be referenced
            void operator()(Never)
            {
            }

            // Undefined
            void operator()(Undefined)
            {
                if (!doc.IsNull())
                    status = false;
            }
        };
    }

    template <class T>
    Optional<T> Read(rapidjson::Document const& doc)
    {
        Optional<T> ret;
        T           val {};

        detail::ReaderVisitor v {doc};
        v(val);
        if (v.status)
            ret = std::move(val);
        return ret;
    }
}}
#pragma GCC visibility pop
