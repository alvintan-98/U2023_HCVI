#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include "EncryptionInterface.h"

#include <sys/types.h>
#include <unistd.h>
#include <iostream>

using namespace stgcore;
using namespace stgcore::Encryption;

BOOST_AUTO_TEST_SUITE(FileAccessTest)

BOOST_AUTO_TEST_CASE(Basic)
{
    GenerateTrusted();
    auto program = Generate("password");

    ResetKeys();
    Import(program);
    BOOST_TEST_REQUIRE(IsProtectedProgram());

    auto pid = getpid();
    auto pgid = getpgid(0);

    BOOST_TEST(!IsAllowedPid(123));
    BOOST_TEST(!IsAllowedPid(pid));
    BOOST_TEST(!IsAllowedPid(pgid));
    BOOST_TEST(!IsAllowedPgid(456));
    BOOST_TEST(!IsAllowedPgid(pid));
    BOOST_TEST(!IsAllowedPgid(pgid));
    
    AllowPid(123);
    BOOST_TEST(IsAllowedPid(123));
    BOOST_TEST(!IsAllowedPgid(123));
    
    AllowPgid(456);
    BOOST_TEST(!IsAllowedPid(456));
    BOOST_TEST(IsAllowedPgid(456));

    AllowPid(pid);
    AllowPgid(pgid);
    BOOST_TEST(IsAllowedPid(pid));
    BOOST_TEST(IsAllowedPgid(pgid));

    DisallowPid(123);
    DisallowPgid(456);
    BOOST_TEST(!IsAllowedPid(123));
    BOOST_TEST(!IsAllowedPgid(123));
    BOOST_TEST(!IsAllowedPid(456));
    BOOST_TEST(!IsAllowedPgid(456));
    BOOST_TEST(IsAllowedPid(pid));
    BOOST_TEST(IsAllowedPgid(pgid));

    BOOST_TEST(GetMountPoint().empty());
    SetMountPoint("/the/mount/point");
    BOOST_TEST(GetMountPoint() == "/the/mount/point");
    SetMountPoint("");
    BOOST_TEST(GetMountPoint().empty());
}

BOOST_AUTO_TEST_SUITE_END()
