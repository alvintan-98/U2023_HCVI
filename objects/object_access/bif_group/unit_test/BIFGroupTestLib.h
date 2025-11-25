#include <BIFGroup.h>
///////////////////////////////////////////////////////////////////////////////////////
// Example of BifGroup derived class
class BIFGroupTest : public BIFGroup
{
public:
    //
    // constructors, destructors, etc.
    BIFGroupTest ();
    //
    // Developer provided functional interface to the tasks.
    bool ExternalAPIFunc1 (UTL::IntM arg1, const UTL::FloatM arg2, const UTL::IntM &arg3, UTL::FloatM &output, UTL::FloatM &output2);
    bool ExternalAPIFunc2 (UTL::IntM1D arg1, UTL::UnsignedM2D arg2, UTL::IntS &output);
    bool ExternalAPIFunc3 (UTL::IntM1D arg1, UTL::UnsignedM2D arg2, UTL::IntS &output);
    bool ExternalAPIFunc4 (UTL::IntM1D & arg1, UTL::IntM2D & arg2, UTL::IntM3D & arg3, UTL::IntML & arg4);
    bool ExternalAPIFunc5 (UTL::UnsignedM1D & arg1, UTL::UnsignedM2D & arg2, UTL::UnsignedM3D & arg3, UTL::UnsignedML & arg4);
    bool ExternalAPIFunc6 (UTL::FloatM1D & arg1, UTL::FloatM2D & arg2, UTL::FloatM3D & arg3, UTL::FloatML & arg4);
    bool ExternalAPIFunc7 (UTL::StringM1D & arg1, UTL::StringM2D & arg2, UTL::StringM3D & arg3, UTL::StringML & arg4);
    bool ExternalResetExceptFunc (UTL::IntM arg1, UTL::IntS &output);
    bool ExternalUserExceptFunc (UTL::IntM arg1, UTL::IntS &output);

private:
    //
    // These pragma statements list the tasks in this BifGroup. The format of the 
    // pragma is:
    // #pragma UTL BifGroupTask <task name> <description> <default execution mode>
    // 
    // These statement give the preprocessor the information it needs to autogenerate 
    // the system interface for the BifGroup tasks.
#pragma UTL BIFGroupTask TaskFunc1 "MyTaskFunc1" BIF_GROUP_MT_PER_SITE
#pragma UTL BIFGroupTask TaskFunc2 "MyTaskFunc2" BIF_GROUP_MT_PER_SITE
#pragma UTL BIFGroupTask TaskFunc3 "MyTaskFunc3" BIF_GROUP_MT_PER_SITE
#pragma UTL BIFGroupTask TaskFunc4 "MyTaskFunc4" BIF_GROUP_MT_PER_SITE
#pragma UTL BIFGroupTask TaskFunc5 "MyTaskFunc5" BIF_GROUP_MT_PER_SITE
#pragma UTL BIFGroupTask TaskFunc6 "MyTaskFunc6" BIF_GROUP_MT_PER_SITE
#pragma UTL BIFGroupTask TaskFunc7 "MyTaskFunc7" BIF_GROUP_MT_PER_SITE
#pragma UTL BIFGroupTask ResetExceptFunc "MyResetExceptFunc" BIF_GROUP_MT_PER_SITE
#pragma UTL BIFGroupTask UserExceptFunc "MyUserExceptFunc" BIF_GROUP_MT_PER_SITE

public: 
    //
    // Developer functions contain the implementation of the BifTasks. The function 
    // name must match the taskName in the pragma statements. Do not overload these 
    // functions, only the task functions may have the name listed in the pragma.
    bool TaskFunc1 (UTL::IntS arg1, const UTL::FloatS arg2, const UTL::IntS &arg3, UTL::FloatS& output, UTL::FloatS &output2);
    bool TaskFunc2 (UTL::IntS1D arg1, UTL::UnsignedS2D arg2, UTL::IntS& output);
    bool TaskFunc3 (UTL::IntS1D arg1, UTL::UnsignedS2D arg2, UTL::IntS& output);
    bool TaskFunc4 (UTL::IntS1D & arg1, UTL::IntS2D & arg2, UTL::IntS3D & arg3, UTL::IntSL & arg4);
    bool TaskFunc5 (UTL::UnsignedS1D & arg1, UTL::UnsignedS2D & arg2, UTL::UnsignedS3D & arg3, UTL::UnsignedSL & arg4);
    bool TaskFunc6 (UTL::FloatS1D & arg1, UTL::FloatS2D & arg2, UTL::FloatS3D & arg3, UTL::FloatSL & arg4);
    bool TaskFunc7 (UTL::StringS1D & arg1, UTL::StringS2D & arg2, UTL::StringS3D & arg3, UTL::StringSL & arg4);
    bool ResetExceptFunc (UTL::IntS arg1, UTL::IntS& output);
    bool UserExceptFunc (UTL::IntS arg1, UTL::IntS& output);
};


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


