#include "stgcore/licensing/server/api/API.h"
#include "stgcore/licensing/server/rest/FlexREST.h"
#include "stgcore/licensing/server/fxe/Manager.h"
#include "stgcore/licensing/server/fxe/FeatureCollection.h"
#include "stgcore/licensing/server/fxe/Feature.h"

#include <ctime>
#include <iostream>
#include <boost/program_options.hpp>
#include <boost/filesystem.hpp>
#include <boost/utility/string_view.hpp>
#include <fmt/format.h>
#include <fmt/chrono.h>

namespace po = boost::program_options;
namespace fs = boost::filesystem;

using namespace stgcore::Licensing;

namespace fmt {
    template<class T>
    struct DateFormatter : formatter<string_view>
    {
        template <typename FormatContext>
        auto format(T const& date, FormatContext& ctx) -> decltype(ctx.out())
        {
            if (!date)
                return formatter<string_view>::format("none", ctx);

            char buffer[32];
            boost::string_view tmp = "";
            if (asctime_r(&date->local, buffer))
            {
                tmp = buffer;
                auto pos = tmp.rfind('\n');
                if (pos != boost::string_view::npos)
                    tmp = tmp.substr(0, pos);
            }
            return formatter<string_view>::format(string_view(tmp.data(), tmp.size()), ctx);
        }
    };

    // Formatters for both the FXE Date type and the REST Date type
    // They use the same member names so the above template can handle both
    template <>
    struct formatter<boost::optional<Feature::Date>> : DateFormatter<boost::optional<Feature::Date>>
    {
    };

    template <>
    struct formatter<boost::optional<FlexREST::Date::Time>> : DateFormatter<boost::optional<FlexREST::Date::Time>>
    {
    };
}

namespace {

    void DisplayFeatures(FeatureCollection const& collection, fmt::string_view title)
    {
        size_t maxNameLength = 19;
        for (auto&& featureExp : collection)
        {
            if (!featureExp)
                continue;
            maxNameLength = std::max(maxNameLength, featureExp->name.size());
        }

        // Header: ============================= Buffer Features =============================
        fmt::print("{:=^{}}\n", title, maxNameLength + 1 + 12 + 28 + 15 + 20);
        // Header:          Name       Count                  Expiration   VendorString HostId
        fmt::print("{:>{}}{:>12}{:>28}{:>15}{:>20}\n",
                   "Name",
                   maxNameLength + 1,
                   "Count",
                   "Expiration",
                   "VendorString",
                   "HostId");

        for (auto&& featureExp : collection)
        {
            if (!featureExp)
                continue;
            auto& feature = *featureExp;

            char             countBuf[15] = "uncounted";
            fmt::string_view count        = countBuf;
            if (!feature.isUncounted)
            {
                auto ret = fmt::format_to_n(countBuf, sizeof(count), "{}", feature.count);
                count    = fmt::string_view(countBuf, ret.size);
            }

            fmt::print("{:>{}}{:>12}{:>28}{:>15}{:>20}\n",
                       feature.name,
                       maxNameLength + 1,
                       count,
                       feature.expiration,
                       feature.vendorString,
                       feature.ethernetHostId);
        }
    }

    void DisplayFeatures(std::vector<FlexREST::Feature> const& collection, fmt::string_view title)
    {
        size_t maxNameLength = 19;
        for (auto&& feature : collection)
        {
            maxNameLength = std::max(maxNameLength, feature.featureName.size());
        }

        // Header: ============================= Server Features =============================
        fmt::print("{:=^{}}\n", title, maxNameLength + 1 + 12 + 28 + 15);
        // Header:                 Name       Count                  Expiration   VendorString
        fmt::print("{:>{}}{:>12}{:>28}{:>15}\n",
                   "Name",
                   maxNameLength + 1,
                   "Count",
                   "Expiration",
                   "VendorString");

        for (auto&& feature : collection)
        {
            char             countBuf[15] = "uncounted";
            fmt::string_view count        = countBuf;
            if (feature.featureCount.num)
            {
                auto ret = fmt::format_to_n(countBuf, sizeof(count), "{}", *feature.featureCount.num);
                count    = fmt::string_view(countBuf, ret.size);
            }

            fmt::print("{:>{}}{:>12}{:>28}{:>15}\n",
                       feature.featureName,
                       maxNameLength + 1,
                       count,
                       feature.expiry.time,
                       feature.vendorString);
        }
    }
}

int main(int argc, char** argv)
{
    std::string exe = fs::read_symlink("/proc/self/exe").filename().string();

    po::variables_map       vm;
    po::options_description desc("License Feature List Tool");
    desc.add_options()                                                                                           //
        ("list,l", "List all available features - this is the default action")                                   //
        ("file,f", po::value<std::string>(), "List all available features on the specified binary license file") //
        ("server,s", po::value<std::string>(), "List all available features on the specified server")            //
        ("help,h", "Display help");

    po::options_description all;
    all.add(desc);

    try
    {
        po::parsed_options parsed = po::command_line_parser(argc, argv)
                                        .options(all)
                                        .style(po::command_line_style::default_style & ~po::command_line_style::allow_guessing)
                                        .run();

        po::store(parsed, vm);
        po::notify(vm);

        if (vm.count("file") && vm.count("server"))
        {
            std::cerr << "Error: Cannot specify both a file and a server\n";
            return 1;
        }

        if (vm.count("help"))
        {
            std::cout << "Usage: " << exe << " [options]\n";
            std::cout << desc << "\n";
            return 0;
        }

        // list features on file
        if (vm.count("file"))
        {
            std::string file = vm["file"].as<std::string>();

            auto manager = check(stgcore::Licensing::Manager::create());

            auto collection = check(manager->fileFeatureCollection(file.c_str(), true));
            DisplayFeatures(collection, " Buffer Features ");
        }
        // list features on server
        else if (vm.count("server"))
        {
            std::string server = vm["server"].as<std::string>();
            FlexREST    srv(server);
            auto        features = srv.features();
            std::sort(features.begin(), features.end(),
                      [](FlexREST::Feature const& lh, FlexREST::Feature const& rh) {
                          return lh.featureName < rh.featureName;
                      });
            DisplayFeatures(features, " Server Features ");
        }
        // list features on whatever sources are defined in /opt/ltx/site/LicensingInfo.xml
        else
        {
            auto sources = API::parseConfig();
            for (auto& source : sources)
            {
                try
                {
                    fmt::print("Reading {} features from: {}\n", source.typeStr, source.value);
                    switch (source.type)
                    {
                    case API::Source::Type::Unknown: {
                        std::string typeStr = source.typeStr;
                        if (typeStr.empty())
                            typeStr = "no type specified";
                        fmt::print(stderr, "Unknown source type not displayed: {} ({})\n", source.value, typeStr);
                        break;
                    }
                    case API::Source::Type::Buffer: {
                        auto manager = check(stgcore::Licensing::Manager::create());

                        auto collection = check(manager->fileFeatureCollection(source.value.c_str(), true));
                        DisplayFeatures(collection, " Buffer Features ");
                        break;
                    }
                    case API::Source::Type::Server: {
                        FlexREST srv(source.value);
                        auto     features = srv.features();
                        std::sort(features.begin(), features.end(),
                                  [](FlexREST::Feature const& lh, FlexREST::Feature const& rh) {
                                      return lh.featureName < rh.featureName;
                                  });
                        DisplayFeatures(features, " Server Features ");
                        break;
                    }
                    case API::Source::Type::Trial: {
                        auto manager = check(stgcore::Licensing::Manager::create());

                        auto collection = check(manager->fileFeatureCollection(source.value.c_str(), true));
                        DisplayFeatures(collection, " Trial Features ");
                        break;
                    }
                    }
                }
                catch (std::exception& ex)
                {
                    fmt::print(stderr, "Error: {}\n", ex.what());
                }
                fmt::print("\n\n");
            }
        }

        return 0;
    }
    catch (std::exception& ex)
    {
        // If we threw, we probably already displayed the version, so let's not display it again here
        std::cout << "Usage: " << exe << " [options]\n";
        std::cerr << desc << "\n\n";
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
}
