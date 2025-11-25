#include <Unison.h>
#include "SureTestFamily.h"


class MySureTest : public UTL::SureTestFamily
{
public:
    MySureTest() {}
    TM_RETURN Execute(const BoolS& /* isShmoo */) { return TM_NO_RETURN; }
};

SURETEST_CLASS(MySureTest);

