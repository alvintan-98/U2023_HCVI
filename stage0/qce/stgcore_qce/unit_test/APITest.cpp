#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>
namespace utf = boost::unit_test;

#include <iostream>

#include "InterfaceImpl.h"

using namespace stgcore;
using namespace stgcore::Encryption;
using namespace stgcore::Encryption::impl;

struct GlobalFixture
{
    GlobalFixture()
    {
        StartServer();
        SetLicenseCheckoutCallback(std::function<bool(bool)>{[](bool) { return true; }});
    }
};


BOOST_GLOBAL_FIXTURE(GlobalFixture);

BOOST_AUTO_TEST_SUITE(APITest)

BOOST_AUTO_TEST_CASE(Events)
{
    BOOST_TEST(!impl::IsProtectedProgram());

    SetRemoteDebugNotificationCallback(std::function<void(bool)>([](bool /*testRemoteDebug*/) {
             // std::cout << "RemoteDebug changed\n";
             // std::cout << testRemoteDebug << std::endl;
         }));

    SetRemoteDebugTimingOutCallback(std::function<bool(std::string const&)>([](std::string const&) -> bool {
             // std::cout << "Timing out: " << str << '\n';
             return true;
         }),
         std::function<void()>([]() {
             // std::cout << "Timed out\n";
         }));

    BOOST_TEST(!impl::IsRemoteDebug());
    auto trusted = GenerateTrusted();
    auto program = Generate("password");
    BOOST_TEST(!impl::IsRemoteDebug());
    BOOST_TEST(EnableRemoteDebugWithPassword("password"));
    BOOST_TEST(impl::IsRemoteDebug());

    ResetKeys();
    BOOST_TEST(!impl::IsRemoteDebug());

    BOOST_TEST(!impl::IsProtectedProgram());
    Import(program);
    BOOST_TEST(impl::IsProtectedProgram());

    ResetKeys();
    BOOST_TEST(impl::IsProtectedProgram());

    ImportTrusted(trusted);
    Import(program);

    BOOST_TEST(!impl::IsRemoteDebug());
    BOOST_TEST(EnableRemoteDebugWithPassword("password"));
    BOOST_TEST(impl::IsRemoteDebug());
    EndRemoteDebugSession();
    BOOST_TEST(!impl::IsRemoteDebug());

    ResetKeys();
    ImportTrusted(trusted);

    ResetKeys();
    BOOST_TEST(impl::IsProtectedProgram());

    Import(program);

    BOOST_TEST(!impl::IsRemoteDebug());
    BOOST_TEST(!EnableRemoteDebugWithPassword("asdf"));
    BOOST_TEST(!impl::IsRemoteDebug());
    BOOST_TEST(EnableRemoteDebugWithPassword("password"));
    BOOST_TEST(impl::IsRemoteDebug());
    EndRemoteDebugSession();
    BOOST_TEST(!impl::IsRemoteDebug());

    SetMountPoint("mymountpoint");
    BOOST_TEST(GetMountPoint() == "mymountpoint");

    BOOST_TEST(!IsAllowedPid(1));
    BOOST_TEST(!IsAllowedPid(123));
    BOOST_TEST(!IsAllowedPid(456));
    AllowPid(123);
    BOOST_TEST(IsAllowedPid(123));
    DisallowPid(123);
    BOOST_TEST(!IsAllowedPid(123));

    BOOST_TEST(!IsAllowedPgid(1));
    BOOST_TEST(!IsAllowedPgid(123));
    BOOST_TEST(!IsAllowedPgid(456));
    AllowPgid(123);
    BOOST_TEST(IsAllowedPgid(123));
    DisallowPgid(123);
    BOOST_TEST(!IsAllowedPgid(123));


    auto b64Global    = ToBase64("Testing 1 2 3", StreamKey::Global);
    auto b64Program   = ToBase64("Testing 1 2 3", StreamKey::Program);
    auto b64UserData  = ToBase64("Testing 1 2 3", StreamKey::UserData);
    auto b64CPPSource = ToBase64("Testing 1 2 3", StreamKey::CPPSource);
    auto b64Datalog   = ToBase64("Testing 1 2 3", StreamKey::Datalog);
    BOOST_TEST(b64Global.find("Testing 1 2 3") == std::string::npos);
    BOOST_TEST(b64Program.find("Testing 1 2 3") == std::string::npos);
    BOOST_TEST(b64UserData.find("Testing 1 2 3") == std::string::npos);
    BOOST_TEST(b64CPPSource.find("Testing 1 2 3") == std::string::npos);
    BOOST_TEST(b64Datalog.find("Testing 1 2 3") == std::string::npos);

    BOOST_TEST(b64Global != b64Program);
    BOOST_TEST(b64Global != b64UserData);
    BOOST_TEST(b64Global != b64CPPSource);
    BOOST_TEST(b64Global != b64Datalog);
    BOOST_TEST(b64Program != b64UserData);
    BOOST_TEST(b64Program != b64CPPSource);
    BOOST_TEST(b64Program != b64Datalog);
    BOOST_TEST(b64UserData != b64CPPSource);
    BOOST_TEST(b64UserData != b64Datalog);
    BOOST_TEST(b64CPPSource != b64Datalog);

    BOOST_TEST(FromBase64(b64Global, StreamKey::Global) == "Testing 1 2 3");
    BOOST_TEST(FromBase64(b64Program, StreamKey::Program) == "Testing 1 2 3");
    BOOST_TEST(FromBase64(b64UserData, StreamKey::UserData) == "Testing 1 2 3");
    BOOST_TEST(FromBase64(b64CPPSource, StreamKey::CPPSource) == "Testing 1 2 3");
    BOOST_TEST(FromBase64(b64Datalog, StreamKey::Datalog) == "Testing 1 2 3");

    BOOST_TEST(FromBase64(b64Global, StreamKey::Program) != "Testing 1 2 3");
    BOOST_TEST(FromBase64(b64Program, StreamKey::UserData) != "Testing 1 2 3");
    BOOST_TEST(FromBase64(b64UserData, StreamKey::CPPSource) != "Testing 1 2 3");
    BOOST_TEST(FromBase64(b64CPPSource, StreamKey::Datalog) != "Testing 1 2 3");
    BOOST_TEST(FromBase64(b64Datalog, StreamKey::Global) != "Testing 1 2 3");

    // std::unique_ptr<std::iostream> CreateIOStream(std::string const& file, std::ios_base::openmode mode, StreamKey key, bool encrypt);

    // void ReadWrite(
    //     std::function<std::streamsize(char* s, std::streamsize n)> const& readFunc,
    //     std::function<void(const char* s, std::streamsize n)> const&      writeFunc,
    //     StreamKey                                                         key);
    
    ResetKeys();
}

BOOST_AUTO_TEST_CASE(Child)
{
    std::vector<bool> remoteDebugEvents;
    std::function<void(bool)> remoteDebugCallback = [&](bool testRemoteDebug) {
        bool remoteDebug = impl::IsRemoteDebug();
        remoteDebugEvents.push_back(remoteDebug);
        // std::cout << testRemoteDebug << std::endl;
    };

    SetRemoteDebugNotificationCallback(remoteDebugCallback);

    std::cout << "Events" << std::endl;
    BOOST_TEST(system("./api_test_child --report_level=no -t APITestClient/Events") == 0);
    BOOST_TEST((remoteDebugEvents == std::vector<bool> {true, false, true, false, true, false}));
    remoteDebugEvents.clear();
}

BOOST_AUTO_TEST_SUITE_END()
