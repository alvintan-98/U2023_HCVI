#pragma once
#include <functional>
#include <type_traits>
#include <future>
#include <mutex>
#include <optional>
#include <iostream>
#include <string>
#include <vector>

#include "node.h"
#include "v8pp/module.hpp"
#include "v8pp/class.hpp"
#include "v8pp/function.hpp"
#include "v8pp/object.hpp"
#include "v8pp/json.hpp"
#include "uv.h"


namespace V8BindUipc {
    namespace detail {
        struct void_type
        {
        };

        template <class T>
        struct is_async_wrapped : std::false_type
        {
        };
    }

    struct ModuleLookup
    {
        ModuleLookup(v8::Isolate* isolate, std::shared_ptr<v8pp::module> top)
            : modules {}
            , isolate(isolate)
            , top(top)
        {
        }
        // If given a name like Ns1.Ns2.Ns3,
        // We need to search backwards to find the last defined namespace
        // ie. if we find Ns1.Ns2, the we create Ns3 and set it into
        // the found namespace.
        v8pp::module& get(std::string_view name)
        {
            std::string_view sep {"::"};
            // If the module already exists, return it
            auto it = modules.lower_bound(name);
            if (it != modules.end() && it->first == name)
                return *it->second;

            // Keep the 'top' module as the default
            std::shared_ptr<v8pp::module> lastMod = top;
            auto                          lastPos = 0;
            auto                          pos     = name.find(sep);
            // Search for sep in the name, one token at a time
            while (pos != std::string_view::npos)
            {
                // Extract the whole string up until the dot
                auto newName = name.substr(0, pos);
                // Extract the piece after the dot
                std::string partialName = static_cast<std::string>(name.substr(lastPos, pos - lastPos));
                // Lookup the whole name
                auto newIt = modules.lower_bound(newName);
                if (newIt != modules.end() && newIt->first == newName)
                {
                    // If found, no need to insert, continue the search
                    lastMod = newIt->second;
                }
                else
                {
                    // Otherwise, create the new module, set it in the old one
                    // using the text after the dot, and insert it into the map
                    auto mod = std::make_shared<v8pp::module>(isolate);
                    lastMod->submodule(partialName.c_str(), *mod);
                    lastMod = mod;
                    modules.insert(newIt, std::make_pair(newName, mod));
                }
                lastPos = pos + sep.size();
                pos     = name.find(sep, lastPos);
            }

            // Once everything before the . is done, process the last token after the last dot (Or the only token if there is no dot)
            pos = name.rfind(sep);
            if (pos != std::string_view::npos)
                ++pos;
            else
                pos = 0;
            std::string partialName = static_cast<std::string>(name.substr(pos + sep.size() - 1));

            auto mod = std::make_shared<v8pp::module>(isolate);
            lastMod->submodule(partialName.c_str(), *mod);
            modules.insert(it, std::make_pair(name, mod));
            return *mod;
        }

    private:
        std::map<std::string_view, std::shared_ptr<v8pp::module>> modules;
        v8::Isolate*                                              isolate;
        std::shared_ptr<v8pp::module>                             top;
    };
}

namespace v8pp {

    // Move support - Probably doesn't actually do a move,
    // but means we need to do less adjusting of UIPC types for V8
    template <class T>
    struct convert<T&&> : convert<T>
    {
    };

    // converter for void_type -> v8::Null
    template <>
    struct convert<V8BindUipc::detail::void_type>
    {
        using from_type = V8BindUipc::detail::void_type;
        using to_type   = v8::Local<v8::Primitive>;

        // No need to convert from V8 back to c++
        static bool is_valid(v8::Isolate*, v8::Local<v8::Primitive>)
        {
            return false;
        }

        static from_type from_v8(v8::Isolate* isolate, v8::Local<v8::Primitive> value)
        {
            return {};
        }

        static to_type to_v8(v8::Isolate* isolate, from_type)
        {
            return v8::Null(isolate);
        }
    };

    // This overrides the default shared_ptr convert behavior to support our object wrappers
    // Basically, if a function returns or accepts a shared_ptr of an async wrapped object,
    // we need to use the async wrapper type instead of the base object type as that's
    // what is registered with v8pp.
    template <class T>
    struct convert<std::shared_ptr<T>, typename std::enable_if<V8BindUipc::detail::is_async_wrapped<T>::value>::type>
    {
        using wrapper_type     = typename V8BindUipc::detail::is_async_wrapped<T>::type;
        using wrapper_ptr_type = std::shared_ptr<wrapper_type>;

        using from_type  = std::shared_ptr<T>;
        using to_type    = v8::Local<v8::Object>;
        using class_type = typename std::remove_cv<T>::type;

        static bool is_valid(v8::Isolate*, v8::Local<v8::Value> value)
        {
            return !value.IsEmpty() && value->IsObject();
        }

        static from_type from_v8(v8::Isolate* isolate, v8::Local<v8::Value> value)
        {
            if (!is_valid(isolate, value))
            {
                return nullptr;
            }
            wrapper_ptr_type ptr = class_<wrapper_type, shared_ptr_traits>::unwrap_object(isolate, value);
            return std::static_pointer_cast<T>(ptr);
        }

        static to_type to_v8(v8::Isolate* isolate, std::shared_ptr<T> const& value)
        {
            wrapper_ptr_type ptr = std::static_pointer_cast<wrapper_type>(value);
            return class_<wrapper_type, shared_ptr_traits>::find_object(isolate, ptr);
        }
    };

    // Needed for UIPC objects that are passed by const&
    // This is nearly a copy from v8pp but using shared_ptr in the convert<>/class_<> calls:
    template <typename T, class ToType = T>
    struct convert_as_shared_ptr
    {
        using wrapper_type = ToType;

        using from_type = T&;
        using to_type   = v8::Local<v8::Object>;

        static bool is_valid(v8::Isolate* isolate, v8::Local<v8::Value> value)
        {
            return convert<std::shared_ptr<wrapper_type>>::is_valid(isolate, value);
        }

        static from_type from_v8(v8::Isolate* isolate, v8::Local<v8::Value> value)
        {
            if (!is_valid(isolate, value))
            {
                throw invalid_argument(isolate, value, "Object");
            }
            auto ptr = convert<std::shared_ptr<wrapper_type>>::from_v8(isolate, value);
            if (ptr)
            {
                return *ptr;
            }
            throw std::runtime_error("failed to unwrap C++ object");
        }

        static to_type to_v8(v8::Isolate* isolate, T const& value)
        {
            auto                  obj    = std::make_shared<wrapper_type>(value);
            v8::Local<v8::Object> result = convert<std::shared_ptr<wrapper_type>>::to_v8(isolate, obj);
            if (!result.IsEmpty())
                return result;
            result = class_<wrapper_type, shared_ptr_traits>::import_external(isolate, obj);
            if (!result.IsEmpty())
                return result;
            throw std::runtime_error("failed to wrap C++ object");
        }
    };

    template <typename T>
    struct convert<T, typename std::enable_if<V8BindUipc::detail::is_async_wrapped<T>::value>::type>
        : convert_as_shared_ptr<T, typename V8BindUipc::detail::is_async_wrapped<T>::type>
    {
    };

}

namespace V8BindUipc {
    using namespace v8;
    namespace detail {
        // Wrapper around the function to convert the 'void' return type to a special void_type type
        // so we can convert it to a v8 type (See above)
        template <class R>
        struct FunctionWrapper
        {
            typedef R type;

            type operator()()
            {
                try
                {
                    return func();
                }
                catch (std::exception& ex)
                {
                    exception = ex.what();
                    return type {};
                }
            }

            std::function<R(void)> func;
            // Unfortunately, nodejs appears to be compiled with libstdc++ and
            // the std::future exception propagation doesn't work, so we store them here:
            std::optional<std::string>& exception;
        };
        template <>
        struct FunctionWrapper<void>
        {
            typedef void_type type;

            type operator()()
            {
                try
                {
                    func();
                }
                catch (std::exception& ex)
                {
                    exception = ex.what();
                }
                return {};
            }

            std::function<void(void)> func;
            // Unfortunately, nodejs appears to be compiled with libstdc++ and
            // the std::future exception propagation doesn't work, so we store them here:
            std::optional<std::string>& exception;
        };

        // Data to send to the std::async thread
        template <class T>
        struct ThreadFuncData
        {
            using function_wrapper_type = FunctionWrapper<T>;
            using type                  = typename function_wrapper_type::type;

            template <class Func>
            ThreadFuncData(Func&& f)
                : func {function_wrapper_type {f, exception}}
                , future {func.get_future()}
                , request {}
                , resolver {}
            {
            }

            std::packaged_task<type()> func;
            std::future<type>          future;
            std::optional<std::string> exception;

            uv_work_t                     request;
            Persistent<Promise::Resolver> resolver;
        };

        // This is the background thread function.
        // ie. it runs the blocking API call
        template <class T>
        void AsyncThreadFunc(uv_work_t* req)
        {
            T* threadDataPtr = static_cast<T*>(req->data);
            T& threadData    = *threadDataPtr;
            // Run the packaged_task in this thread
            // The results or exceptions will be stored in the task
            // and can be checked later with the std::future.
            threadData.func();
        }

        // This is the async complete function, called in the main loop
        // once the thread function completes
        template <class T>
        void AsyncThreadComplete(uv_work_t* req, int status)
        {
            T* threadDataPtr = static_cast<T*>(req->data);
            T& threadData    = *threadDataPtr;
            req->data        = nullptr;

            // Clean up the thread data when we're done:
            std::unique_ptr<T> deleter {threadDataPtr};

            Isolate*            isolate = Isolate::GetCurrent();
            v8::HandleScope     handleScope(isolate);
            node::CallbackScope callback_scope(isolate, v8::Object::New(isolate), node::async_context {0, 0});


            v8::Local<v8::Promise::Resolver> local = v8::Local<v8::Promise::Resolver>::New(isolate, threadData.resolver);

            // Resolve the V8 promise:
            try
            {
                threadData.future.wait();
                auto result = threadData.future.get();
                if (threadData.exception)
                    local->Reject(isolate->GetCurrentContext(), v8pp::to_v8(isolate, *threadData.exception)).ToChecked();
                else
                    local->Resolve(isolate->GetCurrentContext(), v8pp::to_v8(isolate, result)).ToChecked();
            }
            catch (const std::exception& ex)
            {
                local->Reject(isolate->GetCurrentContext(), v8pp::to_v8(isolate, ex.what())).ToChecked();
            }
        }
    }

    // External API to provide async/await support for a pybind11 function/method.
    // Example usage: return BindAsync([](){ return obj.method(); });
    template <class Func>
    Local<Promise> WrapAsync(Func&& func)
    {
        // Traits to create the FunctionWrapper
        // This abstraction is needed to support functions that have a void return type
        using orig_return_type = decltype(func());
        using data_type        = detail::ThreadFuncData<orig_return_type>;

        // Create data that we share with the async thread that will run the function:
        data_type* threadDataPtr = new data_type {func};
        data_type& threadData    = *threadDataPtr;

        // Store the function to call:
        threadData.request.data = threadDataPtr;

        // Set up V8 promise:
        Isolate* isolate = Isolate::GetCurrent();
        auto     context = isolate->GetCurrentContext();

        auto localResolver = v8::Promise::Resolver::New(context).ToLocalChecked();
        auto promise       = localResolver->GetPromise();

        threadData.resolver.Reset(isolate, localResolver);

        uv_queue_work(uv_default_loop(), &threadData.request, detail::AsyncThreadFunc<data_type>, detail::AsyncThreadComplete<data_type>);

        return promise;
    }
}

// Convert to V8 type support for toJSON:
namespace V8BindUipc {
    namespace detail {
        struct Visitor
        {
            template <class T>
            inline auto convert(T const& member)
            {
                // Numbers
                if constexpr (std::is_integral<T>::value)
                    return v8pp::to_v8(isolate, member);
                // Strings
                else if constexpr (std::is_same<T, std::string>::value)
                    return v8pp::to_v8(isolate, member);
                // Other (Enum and objects)
                else if constexpr (LTXC::Uipc::traits<T>::value)
                {
                    // Enum
                    if constexpr (std::is_enum<T>::value)
                        return v8pp::to_v8(isolate, static_cast<size_t>(member));
                    // Object
                    else if constexpr (std::is_class<T>::value)
                    {
                        v8::Local<v8::Object> newObject = v8::Object::New(isolate);
                        Visitor               visitor {isolate, context, newObject};
                        LTXC::Uipc::traits<T>::apply(member, visitor);

                        return newObject;
                    }
                }
                else
                {
                    return v8::Undefined(isolate);
                }
            }

            // Member key->value
            template <class T>
            inline void operator()(const char* name, T const& member)
            {
                auto nameObj = v8pp::to_v8(isolate, name);
                object->Set(nameObj, convert(member));
            }

            // Member key->map
            template <class T>
            inline void operator()(const char* name, std::map<std::string, T> const& map)
            {
                v8::Local<v8::Object> obj = v8::Object::New(isolate);
                for (auto const& [key, val] : map)
                {
                    auto keyObj = v8pp::to_v8(isolate, key);
                    obj->Set(keyObj, convert(val));
                }
                auto nameObj = v8pp::to_v8(isolate, name);
                object->Set(nameObj, obj);
            }

            // Member key->array
            template <class T>
            inline void operator()(const char* name, std::vector<T> const& member)
            {
                uint32_t const       size  = static_cast<uint32_t>(member.size());
                v8::Local<v8::Array> array = v8::Array::New(isolate, size);
                size_t               it    = 0;
                for (auto&& val : member)
                {
                    array->Set(it++, convert(val));
                }
                auto nameObj = v8pp::to_v8(isolate, name);
                object->Set(nameObj, array);
            }
            v8::Isolate*            isolate;
            v8::Local<v8::Context>& context;
            v8::Local<v8::Object>&  object;
        };
    }

    // Uses a visitor pattern to visit the UIPC object with the above visitor
    // This depends on the traits apply() method generated by idlc.
    template <class T>
    inline v8::Local<v8::Object> ToV8(T const& data, v8::Isolate* isolate = v8::Isolate::GetCurrent())
    {
        v8::EscapableHandleScope scope(isolate);
        v8::Local<v8::Context>   context = isolate->GetCurrentContext();
        v8::Local<v8::Object>    result  = v8::Object::New(isolate);

        detail::Visitor visit {isolate, context, result};
        LTXC::Uipc::traits<T>::apply(data, visit);

        return scope.Escape(result);
    }
}
