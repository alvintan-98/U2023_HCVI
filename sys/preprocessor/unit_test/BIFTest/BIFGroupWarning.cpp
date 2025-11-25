#include <Unison.h>
#include <BIFGroup.h>

#pragma UTL BIFGroupInstantiate MyNamespace::MyNamespace2::BIFChainTest
#pragma UTL BIFGroupInstantiate BIFChainTest


namespace MyNamespace { namespace MyNamespace2 {

class BIFChainTest : public BIFChain
{
public:
    BIFChainTest ();
    bool ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output);

private:
#pragma UTL BIFGroupTask TaskFuncWithPinML1 "MyTaskFuncWithPinML1" BIF_GROUP_MT_PER_SITE

public:
    bool TaskFuncWithPinML1 (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output);
};

BIFChainTest BIFChainTestInstance;


BIFChainTest::BIFChainTest () : BIFChain ("MyBIFChainTest", "BIFChainTest", "BIFChainTestFileter", "BIFChainTestSubFilter")
{
}

bool BIFChainTest::ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output)
{
    return Execute ("TaskFuncWithPinML1", arg1, arg2, output);
}


bool BIFChainTest::TaskFuncWithPinML1 (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output)
{
    output = arg2 * 5;
    return true;
}


} }


class BIFChainTest : public BIFChain
{
public:
    BIFChainTest ();
    bool ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output);

private:
#pragma UTL BIFGroupTask TaskFuncWithPinML2 "MyTaskFuncWithPinML2" BIF_GROUP_MT_PER_SITE

public:
    bool TaskFuncWithPinML2 (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output);
};

BIFChainTest BIFChainTestInstance;


BIFChainTest::BIFChainTest () : BIFChain ("MyBIFChainTest", "BIFChainTest", "BIFChainTestFileter", "BIFChainTestSubFilter")
{
}

bool BIFChainTest::ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output)
{
    return Execute ("TaskFuncWithPinML2", arg1, arg2, output);
}

bool BIFChainTest::TaskFuncWithPinML2 (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output)
{
    //cout << "BIFChainTest::TaskFuncWithPinML2 pinml=" << arg1.GetText() << " value=" << arg2.GetText() << endl;
    output = arg2 * 5;
    return true;
}



namespace MyNamespace3 {

class BIFChainTest : public BIFChain
{
public:
    BIFChainTest ();
    bool ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output);

private:
#pragma UTL BIFGroupTask TaskFuncWithPinML3 "MyTaskFuncWithPinML" BIF_GROUP_MT_PER_SITE

public:
    bool TaskFuncWithPinML3 (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output);
};

BIFChainTest BIFChainTestInstance;


BIFChainTest::BIFChainTest () : BIFChain ("MyBIFChainTest", "BIFChainTest", "BIFChainTestFileter", "BIFChainTestSubFilter")
{
}

bool BIFChainTest::ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output)
{
    return Execute ("TaskFuncWithPinML3", arg1, arg2, output);
}


bool BIFChainTest::TaskFuncWithPinML3 (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output)
{
    //cout << "BIFChainTest::TaskFuncWithPinML3 pinml=" << arg1.GetText() << " value=" << arg2.GetText() << endl;
    output = arg2 * 5;
    return true;
}

}


#pragma UTL BIFGroupInstantiate BIFChainTest2
namespace MyNamespace { namespace MyNamespace2 {

class BIFChainTest2 : public BIFChain
{
public:
    BIFChainTest2 ();
    bool ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output);

private:
#pragma UTL BIFGroupTask TaskFuncWithPinML1 "MyTaskFuncWithPinML1" BIF_GROUP_MT_PER_SITE

public:
    bool TaskFuncWithPinML1 (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output);
};

BIFChainTest2 BIFChainTest2Instance;


BIFChainTest2::BIFChainTest2 () : BIFChain ("MyBIFChainTest", "BIFChainTest", "BIFChainTestFileter", "BIFChainTestSubFilter")
{
}

bool BIFChainTest2::ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output)
{
    return Execute ("TaskFuncWithPinML1", arg1, arg2, output);
}


bool BIFChainTest2::TaskFuncWithPinML1 (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output)
{
    output = arg2 * 5;
    return true;
}


} }

