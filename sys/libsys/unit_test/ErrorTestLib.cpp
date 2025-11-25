#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <limits>
#include <iterator>
#include <utility>

#include "BacktraceSupport.h"
#include "cxa_demangle.h"

// Include valgrind.h so we can skip the test below if running on valgrind
#include "/user/tools/linux/Development/valgrind/v3.8.1/2.6.32/include/valgrind/valgrind.h"

TEST(TestError)
{
   ERR.ReportError( ERR_GENERIC_WARNING, "Testing Fault Handling Bifs 1",
                    IntS( 12 ), SITE_1, UTL_VOID );
}
extern void GetStack();

TEST(TestNew)
{
    {
        std::string backtrace = GetStackString(); size_t line = __LINE__;
        std::stringstream strm;
        strm << __FILE__ << ":" << line;
        size_t pos = backtrace.find(strm.str());
        CHECK(pos != std::string::npos);
    }

	// Trying to create a huge FloatS1D array will throw a bad_alloc
	// exception from new(). However, this does not happen when running
	// with valgrind. It just reports an error. So if we are running
	// with valgrind, then lets just ignore the testcase.

	if (RUNNING_ON_VALGRIND || getenv("DO_VALGRIND"))
		return;

#ifndef __x86_64__
    try
    {
        FloatS1D s1d(std::numeric_limits<int>::max());
    }
    catch (const std::bad_alloc & ex)
    {
        std::string error = ex.what();
        CHECK(error.find("TestNew") != std::string::npos);
    }
#endif
    {
        std::string backtrace = GetStackString(); size_t line = __LINE__;
        std::stringstream strm;
        strm << __FILE__ << ":" << line;
        size_t pos = backtrace.find(strm.str());
        CHECK(pos != std::string::npos);
    }
}

TEST(TestDemangle)
{
    auto symbols = {
        std::make_pair(
            "_ZL10GlobalVarsv",
            std::string("GlobalVars()")
        ),
        std::make_pair(
            "_ZN10utl_BasicMILN3UTL7SV_TYPEE1EEaSERK19utl_SVDataContainerILS1_1ELNS0_9SV_CONFIGE2EE",
            std::string("utl_BasicM<(UTL::SV_TYPE)1>::operator=(utl_SVDataContainer<(UTL::SV_TYPE)1, (UTL::SV_CONFIG)2> const&)")
        )
    };

    auto it = symbols.begin();
    for(; it != symbols.end(); ++it)
    {
        auto & pair = *it;
        int status;
        size_t size = 0;

        char * buf = __cxxabiv1::demangle(pair.first, 0, &size, &status);

        CHECK(pair.second.compare(buf) == 0);

        if (size > 0)
            free(buf);
    }
}