#include <Unison.h>
#include <BIFGroup.h>


namespace NAMESPACE {
class BIFChainTestB : public BIFChain
{
public:
    BIFChainTestB ();
    bool ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output);

private:
#pragma UTL BIFGroupTask TaskFuncWithPinMLB "MyTaskFuncWithPinMLB" BIF_GROUP_MT_PER_SITE


public:
    bool TaskFuncWithPinMLB (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output);
};


#pragma UTL BIFGroupInstantiate BIFChainTestB
BIFChainTestB BIFChainTestInstanceB;


BIFChainTestB::BIFChainTestB () : BIFChain ("MyBIFChainTest", "BIFChainTest", "BIFChainTestFileter", "BIFChainTestSubFilter")
{
}

bool BIFChainTestB::ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output)
{
    return Execute ("TaskFuncWithPinMLB", arg1, arg2, output);
}


bool BIFChainTestB::TaskFuncWithPinMLB (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output)
{
    output = arg2 * 5;
    return true;
}



class BIFChainTestC : public BIFChain
{
public:
    BIFChainTestC ();
    bool ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output);

private:
#pragma UTL BIFGroupTaskC TaskFuncWithPinMLC "MyTaskFuncWithPinMLC" BIF_GROUP_MT_PER_SITE

public:
    bool TaskFuncWithPinMLC (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output);
};

BIFChainTestC BIFChainTestInstanceC;
#pragma UTL BIFGroupInstantiate BIFChainTestC

BIFChainTestC::BIFChainTestC () : BIFChain ("MyBIFChainTest", "BIFChainTest", "BIFChainTestFileter", "BIFChainTestSubFilter")
{
}

bool BIFChainTestC::ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output)
{
    return Execute ("TaskFuncWithPinMLC", arg1, arg2, output);
}


bool BIFChainTestC::TaskFuncWithPinMLC (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output)
{
    output = arg2 * 5;
    return true;
}
}

