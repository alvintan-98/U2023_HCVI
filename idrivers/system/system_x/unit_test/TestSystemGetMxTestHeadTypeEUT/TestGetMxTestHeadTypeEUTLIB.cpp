#include <Unison.h>
#include <unit_test/LtxUtso.h>

TEST(GetTestHeadType)
{
    std::cout << "SYS.GetTestHeadType() = " << SYS.GetTestHeadType() << std::endl;
    CHECK_EQUAL("MX", SYS.GetTestHeadType());
}
