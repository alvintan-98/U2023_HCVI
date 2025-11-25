#pragma once

#define BOOST_TEST_NO_MAIN
#define BOOST_TEST_ALTERNATIVE_INIT_API
#include "boost/test/included/unit_test.hpp"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include <stdlib.h>
#include "unit_test/ShmSemaphore.h"

typedef bool (*BoolFuncPtrType)();
extern char* tr_program_name;
extern bool LtxSoftwareUnitTest;
extern bool LtxUnitTestProgram;
extern bool UTSetupEnvision(
    const char *UTName,
    const char *evoFilesToLoad[],
    BoolFuncPtrType preSetupFunc,
    BoolFuncPtrType postSetupFunc,
    BoolFuncPtrType preLoadFunc);

extern void UTCleanupEnvision();
extern int UnitTestProgramUnexpectedErrors();

struct CheckForUnexpectedErrors
{
    ~CheckForUnexpectedErrors()
    {
        extern int UnitTestProgramUnexpectedErrors();
        using namespace boost;
        BOOST_TEST_SETUP_ASSERT(!UnitTestProgramUnexpectedErrors(), "Unexpected reported errors.");
    }
};
BOOST_GLOBAL_FIXTURE( CheckForUnexpectedErrors );

namespace LTXC { namespace BoostUT {

    struct Cleanup
    {
        ~Cleanup()
        {
            UTCleanupEnvision();
        }
    };

    inline bool BoostInitUnitTest() { return true; }
    inline int BoostTestMain(int argc, char * argv[], const char * UNO = NULL, BoolFuncPtrType pre = NULL, BoolFuncPtrType post = NULL, BoolFuncPtrType preload = NULL)
    {
        LtxUnitTestProgram = LtxSoftwareUnitTest = true;
        tr_program_name = argv[0];

        const char *evoFiles[] = { UNO, NULL };
        if (!UTSetupEnvision(argv[0], evoFiles, pre, post, preload))
            return 1;

        Cleanup _cleanup __attribute__((unused));

        ShmSemaphore sem;
        return boost::unit_test::unit_test_main(&BoostInitUnitTest, argc, argv);
    }
} }

#define RUN_TESTS() \
    int main(int argc, char* argv[]) { return LTXC::BoostUT::BoostTestMain(argc, argv, NULL, NULL, NULL); }

#define RUN_TESTS_WITH_SETUP(pre,post) \
    int main(int argc, char* argv[]) { return LTXC::BoostUT::BoostTestMain(argc, argv, NULL, pre, post); }

#define RUN_TESTS_WITH_PRE_SETUP(pre) \
    int main(int argc, char* argv[]) { return LTXC::BoostUT::BoostTestMain(argc, argv, NULL, pre, NULL); }

#define RUN_TESTS_UNO(uno) \
    int main(int argc, char* argv[]) { return LTXC::BoostUT::BoostTestMain(argc, argv, uno, NULL, NULL); }

#define RUN_TESTS_UNO_WITH_SETUP(uno,pre,post) \
    int main(int argc, char* argv[]) { return LTXC::BoostUT::BoostTestMain(argc, argv, uno, pre, post); }

#define RUN_TESTS_UNO_WITH_PRE_SETUP(uno,pre) \
    int main(int argc, char* argv[]) { return LTXC::BoostUT::BoostTestMain(argc, argv, uno, pre, NULL); }
