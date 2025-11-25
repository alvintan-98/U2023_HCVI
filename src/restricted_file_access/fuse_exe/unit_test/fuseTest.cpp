#include <array>
#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE Fuse Test
#include <boost/test/unit_test.hpp>

#include "restricted_file_access/fuse_exe/fuselib.h"

#include <filesystem>
#include <chrono>
#include <fstream>
#include <sstream>
#include <string_view>
#include <valgrind/valgrind.h>
#include <boost/process.hpp>

namespace fs = std::filesystem;
namespace bp = boost::process;

using namespace stgcore::RestrictedFileAccessFuse;
using namespace std::chrono_literals;

namespace {
    constexpr std::string_view ipsum = R"(Lorem ipsum dolor sit amet, at nulla metus. Nec in ac dui a sollicitudin. Fusce porta a phasellus amet pharetra massa, non ligula elit, dolor urna, magna ligula mauris erat nunc vestibulum. Etiam suscipit metus leo in magna egestas, pellentesque malesuada quam blandit tempor diam. Ultrices libero luctus sapien elementum.

Nullam ut suspendisse sit elit, nulla morbi vivamus laoreet, adipiscing tellus lectus mauris donec, donec pede urna ac ultrices arcu dis. Sed lectus, nibh lobortis orci tellus sem orci aliquam, lacus aliqua, ut phasellus porta. Inceptos mollis amet, etiam non pellentesque eleifend interdum ullamcorper sed, suspendisse libero non, orci elementum mattis eu pharetra. Donec vivamus imperdiet, orci sollicitudin integer perspiciatis sapien mauris, tempor pretium nam, sapien parturient aliquam, maecenas ipsum imperdiet et purus tortor. Cubilia nibh lacus nec fusce, dui urna ac. Tristique ipsum vestibulum, magna ut, enim libero quam, et sodales. Quis non sagittis et, pulvinar sit, rutrum praesent vivamus fermentum maecenas ut, pellentesque vestibulum ac gravida pellentesque pulvinar, aut augue mattis tincidunt in. Dui nunc felis facilisi in sociis, fermentum condimentum eros maecenas metus. Mauris sed egestas a, ligula dui integer id orci, erat tincidunt, non suspendisse sollicitudin non mattis dictum fermentum, eget wisi wisi id.

Turpis elementum odit duis facilisis, donec reiciendis neque pellentesque in, mauris aliquet, vel ac ligula. Nam fusce mattis, est cursus dui, amet integer sapien donec a nulla proin, leo in amet imperdiet arcu. Purus dolor lacus amet integer est aliquam, risus pellentesque natoque eu, penatibus taciti et, velit mi nibh. Suspendisse duis in duis sodales quis, tortor est interdum nunc. Sed quam sed mauris malesuada commodo, eleifend qui quis in praesent tortor accumsan, non molestie wisi in lorem rhoncus id. Mi vel non ut ac eros ante.

Nulla feugiat amet odio sit ut sem, non mollis parturient dolor, consequat sit. Sapien magnis vestibulum nesciunt vel a. Justo quis, et in ipsum, at convallis, erat nibh suspendisse dignissim, id duis elit convallis porta neque. Sit aliquam facilisis pede wisi, ac cum nec turpis. Habitant massa suscipit integer lobortis.)";

    // Returns a lambda for the BOOST_*_EXCEPTION predicate
    // to compare the exception string and add context in case it fails
    inline auto expectThrow(const char* str)
    {
        return [str](std::exception const& ex) {
            BOOST_TEST_INFO(std::string("Actual: \"") + ex.what() + '"');
            return std::string(ex.what()) == str;
        };
    }
}

BOOST_AUTO_TEST_CASE(FuseMountTest)
{
    // uncomment to enable tracelog, but clearcase will be unhappy
    // {
    //     auto logsDir = bfs::current_path() / "logs";
    //     bfs::remove_all(logsDir);
    //     setenv("LTXC_TRACELOG_DIR", logsDir.c_str(), 1);
    //     setenv("LTXC_TRACELOG", "STGCORE_FUSE", 1);
    //     setenv("STGCORE_FUSE_DEBUG", "1", 1);
    // }

    fs::path mountPath = fs::current_path() / "mount";
    Mount    mnt(
        mountPath.string(),
        [](pid_t) { return true; },
        [](std::string const& path, std::ios_base::openmode mode) { return std::make_unique<std::fstream>(path, mode); },
        {});

    auto origPerms = fs::perms::owner_read | fs::perms::owner_write | fs::perms::group_read | fs::perms::group_write | fs::perms::others_read;

    fs::path testFilePath        = fs::current_path() / "testFile1";
    fs::path mountedTestFilePath = mountPath / "testFile1";

    size_t count = RUNNING_ON_VALGRIND ? 1 : 10;

    for (size_t it = 0; it < count; ++it)
    {
        {
            // Remove if exists, ignore otherwise
            std::error_code ec;
            fs::remove(testFilePath, ec);

            // Create file
            std::ofstream strm(testFilePath, std::ios::trunc);
            strm << ipsum;

            // Set permissions to the default expected ones
            fs::permissions(
                testFilePath,
                origPerms,
                fs::perm_options::replace);
        }

        mnt.AddFile(testFilePath.string());

        if (RUNNING_ON_VALGRIND)
        {
            std::cout << "Detected valgrind, running simple cat test" << std::endl;
            bp::ipstream is; // reading pipe-stream
            bp::child    c("/usr/bin/cat", mountedTestFilePath.string(), bp::std_out > is);

            std::string fullStr;
            std::string line;

            std::stringstream sstrm;

            while (c.running())
            {
                std::array<char, ipsum.size() + 1> buff {};
                is.read(buff.data(), buff.size());
                fullStr += buff.data();
            }

            c.wait();

            // Get anything we didn't get from above
            {
                std::array<char, ipsum.size() + 1> buff {};
                is.read(buff.data(), buff.size());
                fullStr += buff.data();
            }

            BOOST_TEST(fullStr == ipsum);
        }
        else
        {
            BOOST_TEST(fs::exists(mountedTestFilePath));

            auto origStatus    = fs::status(testFilePath);
            auto status        = fs::status(testFilePath);
            auto mountedStatus = fs::status(mountedTestFilePath);
            BOOST_TEST(fs::is_regular_file(status));
            BOOST_TEST(fs::is_regular_file(mountedStatus));
            BOOST_TEST((status == mountedStatus));
            BOOST_TEST((status.permissions() == origPerms));

            {
                std::ifstream     strm(mountedTestFilePath);
                std::stringstream strstrm;
                strstrm << strm.rdbuf();
                BOOST_TEST(strstrm.str() == ipsum);
            }

            {
                std::ofstream strm(mountedTestFilePath);
                strm << "testing writing";
            }

            {
                std::ifstream     strm(testFilePath);
                std::stringstream strstrm;
                strstrm << strm.rdbuf();
                BOOST_TEST(strstrm.str() == "testing writing");
            }

            // Test setting permissions
            fs::permissions(
                mountedTestFilePath,
                fs::perms::owner_all,
                fs::perm_options::replace);

            status        = fs::status(testFilePath);
            mountedStatus = fs::status(mountedTestFilePath);
            BOOST_TEST((origStatus != status));
            BOOST_TEST((status == mountedStatus));
            BOOST_TEST((status.permissions() == fs::perms::owner_all));

            // Restore permissions
            fs::permissions(
                mountedTestFilePath,
                origPerms,
                fs::perm_options::replace);
            status        = fs::status(testFilePath);
            mountedStatus = fs::status(mountedTestFilePath);
            BOOST_TEST((origStatus == status));
            BOOST_TEST((status == mountedStatus));
            BOOST_TEST((status.permissions() == origPerms));
        }

        mnt.RemoveFile(testFilePath.string());
    }
}