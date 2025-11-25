#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/numeric/Random.h"
#include <iostream>

using namespace LTXC;

namespace {
	class TestRandom : public Cosmos::UnitTest {
	public:
		void Run();
		bool DoTest();
	};
}

void TestRandom::Run()
{
	UT_CONFIRM(DoTest());
}

bool TestRandom::DoTest()
{
    int32_t random_result;
    Cosmos::random_r(&random_result);
    std::cout << random_result << std::endl;
    std::cout << "RAND_R: " << Cosmos::rand_r() << std::endl;
    double dresult;
    long lresult;
    long mresult;
    Cosmos::drand48_r(&dresult);
    Cosmos::lrand48_r(&lresult);
    Cosmos::mrand48_r(&mresult);
    std::cout << "DRAND48: " << dresult << std::endl;
    std::cout << "LRAND48: " << lresult << std::endl;
    std::cout << "MRAND48: " << mresult << std::endl;
	return true;
}

int main (int argc, char ** argv)
{
	TestRandom test;
	test.DoRun();
	return 0;
}
