#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE UBI_Unit_Test
#include <boost/test/unit_test.hpp>
#include "UipcInterfaces.h"
#include "LoadProgramFixture.h"

using namespace std;
using namespace LTXC;
void UBISpecTest();
void UBIFlowTest();
void UBISubFlowTest();
void UBIFlowNodeTest();
void UBILimitTableTest();
void UBIBinMapTest();
void UBIWaferDescriptorTest();

struct SimpleProgram : public LoadProgramFixture
{
    SimpleProgram() : LoadProgramFixture("/vobs/objects/ubi_impl/unit_test/SimpleTest.una") {}
    virtual ~SimpleProgram() {}
};

BOOST_FIXTURE_TEST_SUITE(SimpleProgramFixture, SimpleProgram)

BOOST_AUTO_TEST_CASE(UBITestCase)
{
    UBISpecTest();
    UBIFlowTest();
    UBISubFlowTest();
    UBIFlowNodeTest();
    UBILimitTableTest();
    UBIBinMapTest();
    UBIWaferDescriptorTest();
}

BOOST_AUTO_TEST_SUITE_END()
