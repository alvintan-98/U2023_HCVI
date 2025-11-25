#include <future>
#ifndef _FILE_OFFSET_BITS
#define _FILE_OFFSET_BITS 64
#endif

#define FUSE_USE_VERSION 35
#include "fuse3/fuse.h"

#include "fuselib.h"
#include "debug.h"
#include "context.h"
#include "operations.h"

#include <cstring>
#include <csignal>

#include <map>
#include <chrono>
#include <future>
#include <mutex>
#include <string>
#include <string_view>
#include <filesystem>
#include <optional>

#include <boost/process.hpp>

#include <valgrind/valgrind.h>

using namespace std::chrono_literals;
namespace fs = std::filesystem;
namespace bp = boost::process;

namespace stgcore::RestrictedFileAccessFuse {

    // fusermount3 can not be ran under valgrind due to setuid
    struct ValgrindContext
    {
        ValgrindContext()
        {
            VALGRIND_CLO_CHANGE("--trace-children=no");
        }
        ~ValgrindContext()
        {
            VALGRIND_CLO_CHANGE("--trace-children=yes");
        }
    };

    // This class manages the overall filesystem context
    // Including the mapping of paths to the real files
    // The filesystem work is handled by operations.cpp
    // Including decrypting files, etc.
    // context.h handles a struct to share some data between this class and the operations.cpp code as fuse callbacks must be C functions
    struct Mount::Impl
    {
        Impl(
            std::string const&           path,
            IsPidAllowedCallbackType&&   isPidAllowedCallback,
            CreateIOStreamCallbackType&& createIOStreamCallback,
            ActualFileSizeCallbackType&& actualFileSizeCallback)
            : path(path)
            , ctx {
                  .getFilePath    = [this](const char* path) { return this->getFilePath(path); },
                  .isPidAllowed   = std::move(isPidAllowedCallback),
                  .createIOStream = std::move(createIOStreamCallback),
                  .actualFileSize = std::move(actualFileSizeCallback),
              }
        {
            ValgrindContext vgCtx {};
            // If the directory already exists, try unmounting it
            try
            {
                debug("unmounting if exists: " + path);
                // Lazy unmount will unmount even in fuse locked up cases
                bp::system("/usr/bin/fusermount3", "-quz", path, bp::std_out > bp::null, bp::std_err > bp::null);
                fs::remove(path);
            }
            catch (std::exception& ex)
            {
                error(ex.what());
            }

            try
            {
                debug("create_directories " + path);
                std::error_code ec;
                fs::create_directories(path, ec);
                fs::permissions(path, fs::perms::all, ec);
            }
            catch (std::exception& e)
            {
                error(e.what());
            }

            fuse_args = FUSE_ARGS_INIT(0, NULL);
            fuse_opt_add_arg(&fuse_args, "exe");
            fuse_opt_add_arg(&fuse_args, "-o");
            // Disable all forms of caching we can
            fuse_opt_add_arg(&fuse_args, "auto_unmount,attr_timeout=0,entry_timeout=0,negative_timeout=0");

            fuse_ops = details::FuseOperations();

            debug("fuse_new");
            fuse_ptr = fuse_new(&fuse_args, &fuse_ops, sizeof(fuse_ops), &ctx);
            if (!fuse_ptr)
            {
                fuse_lib_help(&fuse_args);
                throw std::runtime_error("failed to initialize fuse");
            }

            // We're going to temporarily redirect STDERR to /dev/null so the auto_unmount spawned process
            // doesn't complain if it tries to cleanup after we've already cleaned up.
            // auto_unmount is only for handling cases where we crashed before cleaning up.
            debug("redirect stderr to devnull for auto_unmount");
            int stderr_fd  = dup(STDERR_FILENO);
            int devnull_fd = open("/dev/null", O_WRONLY);
            if (dup2(devnull_fd, STDERR_FILENO) == -1)
                error("failed to redirect stderr to /dev/null for auto_unmount errors: " + std::string(strerror(errno) ?: "unknown error"));
            close(devnull_fd);

            debug("fuse_mount");
            if (fuse_mount(fuse_ptr, path.c_str()) != 0)
                throw std::runtime_error("failed to mount fuse at " + path);

            // Restore stderr
            debug("restore stderr");
            if (dup2(stderr_fd, STDERR_FILENO) == -1)
                error("failed to redirect stderr to back to STDERR: " + std::string(strerror(errno) ?: "unknown error"));
            close(stderr_fd);

            auto pidPromise = std::make_shared<std::promise<pid_t>>();
            auto pidFuture  = pidPromise->get_future();
            fuse_future     = std::async([this, pidPromise] {
                debug("fuse thread, setvalue for pidPromise");
                pidPromise->set_value(syscall(SYS_gettid));
                this->run();
            });
            debug("wait on fuse pidFuture");
            fuse_thread_id = pidFuture.get();
        }

        ~Impl()
        {
            debug("fuse object destructor");
            if (!fuse_ptr)
                return;
            try
            {
                stop();
                fs::remove(path);
            }
            catch (std::exception& ex)
            {
                error(ex.what());
            }
        }

        void stop()
        {
            debug("fuse object destructor");
            ctx.shouldExit = true;
            if (!fuse_ptr)
                return;

            ValgrindContext vgCtx {};

            // Trigger fuse to wake up
            debug("fuse_exit");
            fuse_exit(fuse_ptr);

            // See: https://fuse-devel.narkive.com/7v00dVLb/unmounting-a-file-system-in-process
            // fixed in https://github.com/libfuse/libfuse/pull/1201 but not in a released version yet
            // Signals appear to correctly exit the loop immediately instead of waiting
            debug("send SIGHUP to fuse thread");
            kill(fuse_thread_id, SIGHUP);

            if (RUNNING_ON_VALGRIND)
            {
                // Running under valgrind causes some fun wake-up issues with the fuse thread...
                // If we spawn an external process, that seems to force it to trigger
                auto status = std::future_status::deferred;
                for (size_t it = 0; it < 6 && status != std::future_status::ready; ++it)
                {
                    bp::spawn("/usr/bin/stat", path, bp::std_out > bp::null, bp::std_err > bp::null);
                    status = fuse_future.wait_for(10s);
                    debug("trying to wake up fuse thread, attempt " + std::to_string(it + 1) + "/100");
                }
                if (status == std::future_status::ready)
                {
                    debug("joining ready fuse thread");
                    fuse_future.get();
                }
                else
                {
                    error("could not join fuse_future");
                }
            }
            else
            {
                // Wait 5 seconds to try and join the future, otherwise exit
                debug("joining fuse thread w/ 5 second timeout");
                if (fuse_future.wait_for(5s) == std::future_status::ready)
                {
                    try
                    {
                        debug("joining ready fuse thread");
                        fuse_future.get();
                    }
                    catch (std::exception& ex)
                    {
                        error(ex.what());
                    }
                }
                else
                {
                    error("could not join fuse_future");
                }
            }

            debug("fuse_unmount");
            fuse_unmount(fuse_ptr);
            debug("fuse_destroy");
            fuse_destroy(fuse_ptr);
            fuse_ptr = nullptr;
            fuse_opt_free_args(&fuse_args);
        }

        void setReady()
        {
            ctx.ready = true;
        }

        void run()
        {
            debug("starting fuse loop");
            // fuse_loop_mt requires things like fs_read to be callable from multiple threads with the same file handle, so use single thread for now
            int ret = fuse_loop(fuse_ptr);
            debug("fuse loop exited " + std::to_string(ret));

            if (ret != 0)
            {
                if (ret < 0)
                {
                    throw std::runtime_error(std::string("fuse_loop exited with errno: ") + strerror(-ret));
                }
                else
                {
                    if (ret == 1)
                    {
                        debug("got exit SIGHUP signal");
                    }
                    else
                    {
                        throw std::runtime_error(std::string("fuse_loop exited with unexpected signal: " + std::to_string(ret)));
                    }
                }
            }
            debug("leaving fuse thread without error");
        }

        void addFile(std::string const& filename)
        {
            std::lock_guard lck {mtx};
            try
            {
                fs::path    path         = filename;
                std::string filenameOnly = path.filename().string();
                auto        toFilename   = fs::canonical(path).string();
                // See SPR 193489 for 2nd argument for resolving symlinks
                debug("add file " + filenameOnly + " to " + toFilename);
                files.insert({filenameOnly, toFilename});
            }
            catch (std::exception& e)
            {
                error(e.what());
            }
        }

        void removeFile(std::string const& filename)
        {
            std::lock_guard lck {mtx};
            try
            {
                fs::path    path         = filename;
                std::string filenameOnly = path.filename().string();
                debug("remove filename " + filenameOnly);
                files.erase(filenameOnly);
            }
            catch (std::exception& e)
            {
                error(e.what());
            }
        }

        std::optional<std::string> getFilePath(const char* path) const
        {
            constexpr std::string_view buildPrefix = "/build";

            std::string name = path ?: "";
            std::string ret;
            try
            {
                if (name.substr(0, buildPrefix.size()) == buildPrefix)
                {
                    ret = name.substr(buildPrefix.size());
                    if (ret.empty())
                        ret = "/";
                }
                else if (name == "/.ready")
                    ret = ".ready";
                else if (name == "/")
                    ret = "/";
                else
                {
                    std::string libsName = name;
                    if (!libsName.empty())
                    {
                        std::lock_guard lock {mtx};
                        auto            it = files.find(libsName.substr(1));
                        if (it != files.end())
                            ret = it->second;
                    }
                    else
                        ret = "/";
                }
            }
            catch (std::exception& e)
            {
                error(e.what());
            }

            if (ret.empty())
                return std::nullopt;
            return ret;
        }

        mutable std::mutex mtx;
        std::string        path;

        details::Context ctx {};

        std::map<std::string, std::string> files;

        std::future<void> fuse_future;
        pid_t             fuse_thread_id = 0;

        struct fuse_args fuse_args
        {
        };
        struct fuse_operations fuse_ops
        {
        };
        struct fuse* fuse_ptr = nullptr;
    };

    Mount::Mount(
        std::string const&           path,
        IsPidAllowedCallbackType&&   isPidAllowedCallback,
        CreateIOStreamCallbackType&& createIOStreamCallback,
        ActualFileSizeCallbackType&& actualFileSizeCallback)
        : impl(std::make_unique<Impl>(path, std::move(isPidAllowedCallback), std::move(createIOStreamCallback), std::move(actualFileSizeCallback)))
    {
    }

    Mount::~Mount()
    {
    }

    void Mount::AddFile(std::string const& filename)
    {
        impl->addFile(filename);
    }

    void Mount::RemoveFile(std::string const& filename)
    {
        impl->removeFile(filename);
    }

    void Mount::Stop()
    {
        impl->stop();
    }

    void Mount::SetReady()
    {
        impl->setReady();
    }

}
