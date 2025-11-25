#include "DCVOptions.h"
#include "details.h"

#include <mutex>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iostream>
#include <boost/filesystem.hpp>

#include <cpptoml.h>

namespace bfs = boost::filesystem;

namespace {

    struct Context
    {
        Context();
        std::vector<std::string> paths;

        mutable std::mutex mtx;
    };

    Context& context()
    {
        static Context* instance = new Context();
        return *instance;
    }

    Context::Context()
    {
        paths.push_back("/opt/ltx/site/dcv_options.cfg");
        const char* simName = getenv("LTX_TESTER");
        if (simName){
          std::stringstream simPath;
          simPath << "/ltx/testers/" << simName << "/settings/dcv_options.cfg";
          paths.push_back(simPath.str());
        }
        paths.push_back("/opt/ltx_nic/settings/dcv_options.cfg");
    }
}

#pragma GCC visibility push(default)
namespace stgcore { namespace DCVConfigOptions {

    bool Options::operator<(Options const& ot) const
    {
        return std::tie(instruments)
               < std::tie(ot.instruments);
    }

    namespace {
        void ParseFile(Options& opt, std::string const& file)
        {
            if (!bfs::is_regular_file(file))
                return;

            // May throw
	   try
            {
            auto configPtr = cpptoml::parse_file(file);
            if (!configPtr)
                return;

            cpptoml::table& config = *configPtr;
            details::fill(opt.instruments, config);
	     }
            catch (std::exception&)
            {
            }
        }
    }


    Options Parse()
    {
        auto&                       ctx = context();
        std::lock_guard<std::mutex> lock {ctx.mtx};

        Options ret = Options();

        for (auto& file : ctx.paths)
        {
            ParseFile(ret, file);
        }

        return ret;
    }


    Options Parse(std::string const& file)
    {
        auto&                       ctx = context();
        std::lock_guard<std::mutex> lock {ctx.mtx};

        Options ret = Options();

        ParseFile(ret, file);

        return ret;
    }

    void AddPath(std::string&& path)
    {
        auto&                       ctx = context();
        std::lock_guard<std::mutex> lock {ctx.mtx};
        auto                        it = std::find(ctx.paths.begin(), ctx.paths.end(), path);
        if (it == ctx.paths.end())
            ctx.paths.push_back(std::move(path));
    }

    void ClearPaths()
    {
        auto&                       ctx = context();
        std::lock_guard<std::mutex> lock {ctx.mtx};
        ctx.paths.clear();
    }

    std::vector<std::string> const& GetPaths()
    {
        auto&                       ctx = context();
        std::lock_guard<std::mutex> lock {ctx.mtx};
        return ctx.paths;
    }

}}
#pragma GCC visibility pop
