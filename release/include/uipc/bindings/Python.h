#pragma once
#include <functional>
#include <type_traits>
#include <future>
#include <mutex>
#include <sstream>
#include <span>

#include <iostream>

#include "pybind11/pybind11.h"
#include "pybind11/stl.h"

#include "uipc/UipcTraits.h"

namespace PyBindUipc {
    namespace py = pybind11;
    namespace detail {
        template <class R>
        struct FunctionWrapper
        {
            typedef R type;

            type operator()()
            {
                return func();
            }

            std::function<R(void)> func;
        };
        template <>
        struct FunctionWrapper<void>
        {
            typedef py::detail::void_type type;

            type operator()()
            {
                func();
                return {};
            }

            std::function<void(void)> func;
        };

        // Data to send to the std::async thread
        template <class T>
        struct ThreadFuncData
        {
            using function_wrapper_type = FunctionWrapper<T>;
            using type                  = typename function_wrapper_type::type;

            template <class Func>
            ThreadFuncData(Func&& f)
                : func {function_wrapper_type {f}}
                , future {func.get_future()}
            {
            }

            std::packaged_task<type()> func;
            std::future<type>          future;

            // asyncio.loop object
            py::object pyLoop;
            // asyncio.future object
            py::object pyFuture;

            // Used for holding the std::async object
            std::future<void> cppFuture;
            std::mutex        cppFutureMtx;
        };

        // This converts C++ exception types into python exception types, used for the async exception handling
        // These are the same conversions that pybind11 uses:
        template <class E>
        struct CToPyException
        {
            static constexpr const char* name = "RuntimeError";
        };
        template <>
        struct CToPyException<std::bad_alloc>
        {
            static constexpr const char* name = "MemoryError";
        };
        template <>
        struct CToPyException<std::domain_error>
        {
            static constexpr const char* name = "ValueError";
        };
        template <>
        struct CToPyException<std::invalid_argument>
        {
            static constexpr const char* name = "ValueError";
        };
        template <>
        struct CToPyException<std::length_error>
        {
            static constexpr const char* name = "ValueError";
        };
        template <>
        struct CToPyException<std::out_of_range>
        {
            static constexpr const char* name = "IndexError";
        };
        template <>
        struct CToPyException<std::range_error>
        {
            static constexpr const char* name = "ValueError";
        };
        template <>
        struct CToPyException<std::exception>
        {
            static constexpr const char* name = "RuntimeError";
        };

        // Handles an exception from the async handling below
        // Uses the above trait objects for the python exception object name
        template <class E, class Func>
        void HandleAsyncException(const E& ex, ThreadFuncData<Func>& threadFuncData)
        {
            // The python exception type (Defaults to RuntimeError for std::exception's we don't special case)
            auto type         = CToPyException<E>::name;
            auto setException = threadFuncData.pyFuture.attr("set_exception").template cast<py::function>();
            // As we're bypassing normal pybind11 stuff with the promise, we can't use it for exceptions
            // Normally it would call PyErr_SetString APIs, but we need to actually pass an exception
            // object to set_exception on the promise.
            // So we find the exception type from python builtins and construct one.
            auto runtimeError = py::module::import("builtins").attr(type);
            setException(runtimeError(ex.what()));
        }

        // This function is used to wake the python event loop back up
        // by queuing a callback into it.
        // It waits on the async future and the shared_ptr should be deleted afterward.
        template <class Func>
        void WakeUpPython(std::shared_ptr<ThreadFuncData<Func>> threadFuncDataPtr)
        {
            py::gil_scoped_acquire gil {};

            auto& threadFuncData = *threadFuncDataPtr;
            // Wake up the main thread:
            auto doCall = threadFuncData.pyLoop.attr("call_soon_threadsafe").template cast<py::function>();
            doCall(py::cpp_function(
                [threadFuncDataPtr]() {
                    auto& threadFuncData = *threadFuncDataPtr;
                    {
                        // We probably don't need to acquire this here as we're running in the main python loop already
                        // But better to be safe
                        py::gil_scoped_acquire gil {};
                        try
                        {
                            // Get the result and resolve the python future
                            threadFuncData.future.wait();
                            auto setResult = threadFuncData.pyFuture.attr("set_result").template cast<py::function>();
                            setResult(py::cast(std::move(threadFuncData.future.get())));
                        }
                        catch (const std::bad_alloc& ex)
                        {
                            HandleAsyncException(ex, threadFuncData);
                        }
                        catch (const std::domain_error& ex)
                        {
                            HandleAsyncException(ex, threadFuncData);
                        }
                        catch (const std::invalid_argument& ex)
                        {
                            HandleAsyncException(ex, threadFuncData);
                        }
                        catch (const std::length_error& ex)
                        {
                            HandleAsyncException(ex, threadFuncData);
                        }
                        catch (const std::out_of_range& ex)
                        {
                            HandleAsyncException(ex, threadFuncData);
                        }
                        catch (const std::range_error& ex)
                        {
                            HandleAsyncException(ex, threadFuncData);
                        }
                        catch (const std::exception& ex)
                        {
                            HandleAsyncException(ex, threadFuncData);
                        }
                    }
                    // Release the python global interpreter lock, we don't need it
                    // And not holding it is best for preventing deadlocks
                    py::gil_scoped_release gil {};

                    // Lock the mutex for touching cppFuture
                    std::lock_guard<std::mutex> lock {threadFuncData.cppFutureMtx};
                    // Join the std::async function
                    threadFuncData.cppFuture.wait();
                }));
        }

        // This is the background thread function.
        // ie. it runs the blocking API call
        template <class Func>
        inline void AsyncThreadFunc(std::shared_ptr<ThreadFuncData<Func>> threadFuncDataPtr)
        {
            auto& threadFuncData = *threadFuncDataPtr;

            threadFuncData.func();
            WakeUpPython(threadFuncDataPtr);
        }

        // Creates the async thread when possible
        template <class Return>
        py::object WrapAsyncImpl(std::function<Return()>&& func)
        {
            // Traits to create the FunctionWrapper

            py::object pyLoop;
            // This may fail in python 2.7 or if we aren't in an async context:
            try
            {
                py::function getRunningLoop = py::module::import("asyncio").attr("get_running_loop").template cast<py::function>();
                pyLoop                      = getRunningLoop();
            }
            catch (std::exception& ex)
            {
                // If we can't use asyncio, call the function and return the value from it
                // We use function_wrapper_type as the func may return void, and if so, we need to instead
                // return py::detail::void_type which gets turned into None in python

                return py::cast([&]() {
                    // This abstraction is needed to support functions that have a void return type
                    using function_wrapper_type = detail::FunctionWrapper<Return>;
                    // This may block, so release the GIL:
                    py::gil_scoped_release gil {};
                    return function_wrapper_type {func}();
                }());
            }

            // Create data that we share with the async thread that will run the function:
            auto  threadFuncDataPtr = std::make_shared<detail::ThreadFuncData<Return>>(func);
            auto& threadFuncData    = *threadFuncDataPtr;

            // Store the python event loop, needed later to wake it up
            threadFuncData.pyLoop = pyLoop;
            // Create and store a python asyncio.Future to support await in python
            py::function createFuture = threadFuncData.pyLoop.attr("create_future").template cast<py::function>();
            threadFuncData.pyFuture   = createFuture();

            // Lock the mutex to prevent use of the cppFuture object until it's assigned below:
            {
                std::lock_guard<std::mutex> lock {threadFuncData.cppFutureMtx};
                // Spawn the thread, store the std::future
                // We pass in threadFuncDataPtr as the only argument
                threadFuncData.cppFuture = std::async(std::launch::async, detail::AsyncThreadFunc<Return>, threadFuncDataPtr);
            }

            return threadFuncData.pyFuture;
        }

        // This is for supporting async callback functions in python servants.
        // This class is inherited by Servant trampoline (pybind inheritable virtual class solution) objects
        // It checks to see if there is an event loop available when the servant object is created and stores it.
        // It provides a per-thread context mechanism to store the required python object data for using the loop
        // in the individual method callbacks. This context data is used in the pybind11 custom type caster for
        // PyBindCoroutineCastType below.
        struct EventLoop
        {
            EventLoop();
            ~EventLoop();

            // This function uses the context below to attempt to execute the src in the event loop
            // and waits for it to be done, then returns the result.
            // GIL must be locked before entering
            // Throws if async result but not in an async context
            static py::object executeCoroutine(py::object const& src);

            struct Context
            {
                Context(py::object const&, py::function const&);
                ~Context();
            };

            py::object   loop;
            py::function runCoroutineThreadsafe;
        };

        struct ServantErrorContext
        {
            struct Data
            {
                const char*                 servantName;
                const char*                 methodName;
                std::function<py::handle()> getSelf;

                struct AdditionalContext
                {
                    std::string subclassName;
                    std::string file;
                    size_t      line;
                };
                static AdditionalContext additional(py::handle, const char* methodName);

                AdditionalContext additional() const;

                std::string what() const;
                std::string what(AdditionalContext const&) const;
            };

            ServantErrorContext(Data&&);
            ~ServantErrorContext();

            static Data const& data();

        private:
            Data previousData;
        };

        // Given a servant instantiation,
        // if no event loop was found and an async method is found, error

        // This works by iterating names and seeing if 'self' has that as an attribute
        // Then getting the code object from the method and seeing if it is a coroutine
        void ServantMethodVerificationCheck(py::handle self, std::span<const char* const> names);

        template <class Client, class Servant, class Trampoline>
        struct ServantMethodVerification
        {
            void operator()(py::detail::value_and_holder& v_h)
            {
                auto obj        = new Trampoline();
                v_h.value_ptr() = obj;

                if (obj->loop)
                    return;

                // Get the list of valid method names
                using traits = typename LTXC::Uipc::template traits<Client>;
                std::span<const char* const> names(traits::names);

                // Convert the pybind11 instance to a PyObject
                auto self = py::handle(reinterpret_cast<PyObject*>(v_h.inst));

                // Verify the above methods are not async, or output an error
                ServantMethodVerificationCheck(self, names);
            }
        };
    }

    // These functions can be used to wrap a method call and make it 'async'.
    // This complicated bit of lambdas below is used to defer the actual method call into WrapAsyncImpl
    // by forwarding the arguments from the pybind11 callback down into the lambda passed to WrapAsyncImpl
    // We use py::object as the return type as WrapAsyncImpl returns a asyncio.future when async is on.
    // If called outside an async function (ie. asyncio.get_running_loop() fails), the call acts
    // like a normal blocking call.
    // We take the class object in by value as a shared_ptr as it needs to be ran from a separate thread
    // so we need to make sure it stays alive. pybind11 automatically detects this and does the right thing.

    // Example usage:
    //    object.def("method", PyBindUipc::WrapAsync(&Object::method));
    //    module.def("function", PyBindUipc::WrapAsync(&function));

    // Non-const member function:
    template <typename Return, typename Class, typename... Arg>
    std::function<py::object(std::shared_ptr<Class>, Arg...)> WrapAsync(Return (Class::*f)(Arg...))
    {
        return [f](std::shared_ptr<Class> c, Arg... args) -> py::object {
            // Store in a std::function to make sure everything that needs to stay alive does.
            std::function<Return()> func = [c, f, args...]() {
                return ((*c).*f)(args...);
            };
            return detail::WrapAsyncImpl(std::move(func));
        };
    }

    // Const member function:
    template <typename Return, typename Class, typename... Arg>
    std::function<py::object(std::shared_ptr<Class>, Arg...)> WrapAsync(Return (Class::*f)(Arg...) const)
    {
        return [f](std::shared_ptr<const Class> c, Arg... args) -> py::object {
            // Store in a std::function to make sure everything that needs to stay alive does.
            std::function<Return()> func = [c, f, args...]() {
                return ((*c).*f)(args...);
            };
            return detail::WrapAsyncImpl(std::move(func));
        };
    }

    // Stand-alone function:
    template <typename Return, typename... Arg>
    std::function<py::object(Arg...)> WrapAsync(Return (*f)(Arg...))
    {
        return [f](Arg... args) -> py::object {
            // Store in a std::function to make sure everything that needs to stay alive does.
            std::function<Return()> func = [f, args...]() {
                return (*f)(args...);
            };
            return detail::WrapAsyncImpl(std::move(func));
        };
    }
}

// Provide an async friendly version of the override impl macros that handles executing coroutines before casting them.
// A custom type handler was looked into but it did not handle void return types well because pybind checks std::is_void
// but that doesn't work well for custom type wrappers.

#define ASYNC_PYBIND11_OVERRIDE_IMPL(ret_type, cname, name, ...)                      \
    do                                                                                \
    {                                                                                 \
        pybind11::gil_scoped_acquire gil;                                             \
        pybind11::function           override                                         \
            = pybind11::get_override(static_cast<const cname*>(this), name);          \
        if (override)                                                                 \
        {                                                                             \
            auto o = override(__VA_ARGS__);                                           \
            if (PyCoro_CheckExact(o.ptr()))                                           \
                o = PyBindUipc::detail::EventLoop::executeCoroutine(o);               \
            if (pybind11::detail::cast_is_temporary_value_reference<ret_type>::value) \
            {                                                                         \
                static pybind11::detail::override_caster_t<ret_type> caster;          \
                return pybind11::detail::cast_ref<ret_type>(std::move(o), caster);    \
            }                                                                         \
            return pybind11::detail::cast_safe<ret_type>(std::move(o));               \
        }                                                                             \
    } while (false)


#define ASYNC_PYBIND11_OVERRIDE_NAME(ret_type, cname, name, fn, ...)                                    \
    do                                                                                                  \
    {                                                                                                   \
        ASYNC_PYBIND11_OVERRIDE_IMPL(PYBIND11_TYPE(ret_type), PYBIND11_TYPE(cname), name, __VA_ARGS__); \
        return cname::fn(__VA_ARGS__);                                                                  \
    } while (false)


#define ASYNC_PYBIND11_OVERRIDE(ret_type, cname, fn, ...) \
    ASYNC_PYBIND11_OVERRIDE_NAME(PYBIND11_TYPE(ret_type), PYBIND11_TYPE(cname), #fn, fn, __VA_ARGS__)
