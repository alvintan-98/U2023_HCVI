#include <Unison.h>
#include <BIFGroup.h>

#pragma UTL BIFGroupInstantiate C::BIFChainTest


namespace B {
class BIFChainTest : public BIFChain
{
public:
    BIFChainTest ();
    bool ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output);

private:

public:
    bool TaskFuncWithPinML (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output);
};

BIFChainTest BIFChainTestInstance;


BIFChainTest::BIFChainTest () : BIFChain ("MyBIFChainTest", "BIFChainTest", "BIFChainTestFileter", "BIFChainTestSubFilter")
{
}

bool BIFChainTest::ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output)
{
    return Execute ("TaskFuncWithPinML", arg1, arg2, output);
}


bool BIFChainTest::TaskFuncWithPinML (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output)
{
    output = arg2 * 5;
    return true;
}
}

namespace C {
class BIFChainTest : public BIFChain
{
public:
    BIFChainTest ();
    bool ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output);

private:
#pragma UTL BIFGroupTask TaskFuncWithPinML "MyTaskFuncWithPinML" BIF_GROUP_MT_PER_SITE

public:
    bool TaskFuncWithPinML (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output);
};

BIFChainTest BIFChainTestInstance;


BIFChainTest::BIFChainTest () : BIFChain ("MyBIFChainTest", "BIFChainTest", "BIFChainTestFileter", "BIFChainTestSubFilter")
{
}

bool BIFChainTest::ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output)
{
    return Execute ("TaskFuncWithPinML", arg1, arg2, output);
}


bool BIFChainTest::TaskFuncWithPinML (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output)
{
    output = arg2 * 5;
    return true;
}
}

