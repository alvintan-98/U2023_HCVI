#pragma once

#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <string>
#include <fstream>

namespace stgcore { namespace unit_test_utils {
    // Compares two files, returns true if they are equal, false otherwise
    inline bool compareFiles(std::string const& lh, std::string const& rh)
    {
        namespace bfs = boost::filesystem;
        std::ifstream file1(lh, std::ifstream::ate | std::ifstream::binary);
        std::ifstream file2(rh, std::ifstream::ate | std::ifstream::binary);

        if (file1.tellg() != file2.tellg())
            return false;

        file1.seekg(0);
        file2.seekg(0);

        std::istreambuf_iterator<char> it1(file1);
        std::istreambuf_iterator<char> it2(file2);

        return std::equal(it1, std::istreambuf_iterator<char>(), it2);
    }

    // Returns a lambda for the BOOST_*_EXCEPTION predicate
    // to compare the exception string and add context in case it fails
    inline auto expectThrow(const char* str)
    {
        return [str](std::exception const& ex) {
            BOOST_TEST_INFO(std::string("Actual: \"") + ex.what() + '"');
            return std::string(ex.what()) == str;
        };
    }

    struct CleanupPreviousTests
    {
        CleanupPreviousTests()
        {
            setpgrp();
            namespace bfs = boost::filesystem;
            BOOST_TEST_INFO("Removing old test files");
            boost::system::error_code ec;
            if (bfs::exists("testFilesDir", ec))
            {
                bfs::perms perms = bfs::perms::owner_all;
                bfs::permissions("testFilesDir", perms);
                bfs::recursive_directory_iterator it("testFilesDir"), end;
                for(; it != end; ++it)
                    bfs::permissions(it->path(), perms);
                bfs::remove_all("testFilesDir");
            }
            bfs::create_directory("testFilesDir");
            originalPermissions = bfs::status("testFilesDir").permissions();
        }

        ~CleanupPreviousTests()
        {
            namespace bfs = boost::filesystem;
            // Restore original permissions to avoid view cleaning issues
            // We don't delete the directory here as it might be useful for debugging
            boost::system::error_code ec;
            if (bfs::exists("testFilesDir", ec))
                bfs::permissions("testFilesDir", originalPermissions);
        }

        boost::filesystem::perms originalPermissions;
    };
}}