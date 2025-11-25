#include "BIFGroupTestLib.h"
using namespace std;
using namespace UTL;

#include "Unison.h"
#include <stdexcept>
#include <unit_test/LtxUtso.h>
#include <unistd.h>
#include <boost/atomic.hpp>
#include "thread_exception.hxx"

BIFGroupTest::BIFGroupTest() : BIFGroup ("MyBIFGroupTest", "BIFGroupTest", "BIFGroupTestFileter", "BIFGroupTestSubFilter")
{
}

bool BIFGroupTest::ExternalAPIFunc1 (IntM arg1, const FloatM arg2, const UTL::IntM &arg3, FloatM &output, FloatM &output2)
{
    cout << "Arg1    " << arg1 << endl;
    cout << "Arg2    " << arg2 << endl;
    cout << "Arg3    " << arg3 << endl;

    BackgroundCalc bgc1;
    bgc1 = Start("TaskFunc1", arg1, arg2, arg3, output);

    IntM arg1b = arg1 + 5;
    FloatM outputb = output;

    BackgroundCalc bgc2 = Start("TaskFunc1", arg1b, arg2, arg3, outputb);
    BackgroundCalc bgc3(bgc2);
    bool ret = bgc1.WaitForCompletion() && bgc3.WaitForCompletion();

    cout << "Output  " << output << endl << endl;
    cout << "Arg1b   " << arg1b << endl;
    cout << "Outputb " << outputb << endl;

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        float result = arg1[si.GetValue()] * arg2[si.GetValue()] * arg3[si.GetValue()];
        if (output[si.GetValue()] != result)
        {
            cout << "Difference! " << output[si.GetValue()] << " " << result << endl;
            ret = false;
        }

        result = arg1b[si.GetValue()] * arg2[si.GetValue()] * arg3[si.GetValue()];
        if (outputb[si.GetValue()] != result)
        {
            cout << "Difference! " << output[si.GetValue()] << " " << result << endl;
            ret = false;
        }
    }

    cout << "Ret = " << ret << endl << endl;;

    return ret;
}

bool BIFGroupTest::TaskFunc1 (IntS arg1, const FloatS arg2, const UTL::IntS &arg3, FloatS& output, FloatS &output2)
{
    sleep(1);   // Give time for the caller to invoke the task twice

    output2 = output; // checking to make sure that output values do not get passed in
    output = arg1 * arg2 * arg3;
    return true;
};

bool BIFGroupTest::ExternalAPIFunc2 (IntM1D arg1, UnsignedM2D arg2, IntS &output)
{
    return Execute ("TaskFunc2", arg1, arg2, output);
}

bool BIFGroupTest::TaskFunc2 (IntS1D arg1, UnsignedS2D arg2, IntS& output)
{
    sleep(1);

    IntM1D m1d(5,10);
    try
    {
        IntM result = MATH.Sum(m1d);
        throw std::runtime_error("Did not get expected exception");
    }
    catch (std::runtime_error & ex)
    {
    }

    return true;
};

bool BIFGroupTest::ExternalAPIFunc3 (IntM1D arg1, UnsignedM2D arg2, IntS &output)
{
    return Execute ("TaskFunc3", arg1, arg2, output);
}

// Test RT Mutex for deadlock case:
bool BIFGroupTest::TaskFunc3 (IntS1D arg1, UnsignedS2D arg2, IntS& output)
{
    IntS result = MATH.Sum(arg1);

    return true;
};

bool BIFGroupTest::ExternalAPIFunc4 (UTL::IntM1D & arg1, UTL::IntM2D & arg2, UTL::IntM3D & arg3, UTL::IntML & arg4)
{
    return Execute ("TaskFunc4", arg1, arg2, arg3, arg4);
}

bool BIFGroupTest::TaskFunc4 (UTL::IntS1D & arg1, UTL::IntS2D & arg2, UTL::IntS3D & arg3, UTL::IntSL & arg4)
{
    static boost::atomic<size_t> size { 2 };
    auto tmpSize = size++;
    arg1.Resize(2,1);
    arg2.Resize(2,3,2);
    arg3.Resize(2,3,4,3);
    arg4.Resize(tmpSize,tmpSize);

    return true;
};

bool BIFGroupTest::ExternalAPIFunc5 (UTL::UnsignedM1D & arg1, UTL::UnsignedM2D & arg2, UTL::UnsignedM3D & arg3, UTL::UnsignedML & arg4)
{
    return Execute ("TaskFunc5", arg1, arg2, arg3, arg4);
}

bool BIFGroupTest::TaskFunc5 (UTL::UnsignedS1D & arg1, UTL::UnsignedS2D & arg2, UTL::UnsignedS3D & arg3, UTL::UnsignedSL & arg4)
{
    static boost::atomic<size_t> size { 2 };
    auto tmpSize = size++;
    arg1.Resize(2,1);
    arg2.Resize(2,3,2);
    arg3.Resize(2,3,4,3);
    arg4.Resize(tmpSize,tmpSize);

    return true;
};

bool BIFGroupTest::ExternalAPIFunc6 (UTL::FloatM1D & arg1, UTL::FloatM2D & arg2, UTL::FloatM3D & arg3, UTL::FloatML & arg4)
{
    return Execute ("TaskFunc6", arg1, arg2, arg3, arg4);
}

bool BIFGroupTest::TaskFunc6 (UTL::FloatS1D & arg1, UTL::FloatS2D & arg2, UTL::FloatS3D & arg3, UTL::FloatSL & arg4)
{
    static boost::atomic<size_t> size { 2 };
    auto tmpSize = size++;
    arg1.Resize(2,1);
    arg2.Resize(2,3,2);
    arg3.Resize(2,3,4,3);
    arg4.Resize(tmpSize,tmpSize);

    return true;
};

bool BIFGroupTest::ExternalAPIFunc7 (UTL::StringM1D & arg1, UTL::StringM2D & arg2, UTL::StringM3D & arg3, UTL::StringML & arg4)
{
    return Execute ("TaskFunc7", arg1, arg2, arg3, arg4);
}

bool BIFGroupTest::TaskFunc7 (UTL::StringS1D & arg1, UTL::StringS2D & arg2, UTL::StringS3D & arg3, UTL::StringSL & arg4)
{
    static boost::atomic<size_t> size { 2 };
    auto tmpSize = size++;
    arg1.Resize(2,"1");
    arg2.Resize(2,3,"2");
    arg3.Resize(2,3,4,"3");
    arg4.Resize(tmpSize,"SL");

    return true;
};

bool BIFGroupTest::ExternalResetExceptFunc (IntM arg1, IntS &output)
{
    return Execute ("ResetExceptFunc", arg1, output);
}

bool BIFGroupTest::ResetExceptFunc (IntS arg1, IntS& output)
{
    sleep(1);

    // simulate user hitting reset while this is running
    throw LTXC::Exception::ResetExecution();

    return true;
};

bool BIFGroupTest::ExternalUserExceptFunc (IntM arg1, IntS &output)
{
    return Execute ("UserExceptFunc", arg1, output);
}

bool BIFGroupTest::UserExceptFunc (IntS arg1, IntS& output)
{
    sleep(1);

    // simulate user code throwing an exception other than the internal BIF error in Func2 above
    throw std::overflow_error("My math ran out of control!");

    return true;
};

BIFGroupTest BIFGroupTestInstance; // The developer must instantiate at least 
                                   //   one instance of the class
#pragma UTL BIFGroupInstantiate BIFGroupTest

BIFChainTest::BIFChainTest () : BIFChain ("MyBIFChainTest", "BIFChainTest", "BIFChainTestFileter", "BIFChainTestSubFilter")
{
}

bool BIFChainTest::ExternalAPIFuncWithPinML (UTL::PinML arg1, UTL::FloatM arg2, UTL::FloatM &output)
{
    return Execute ("TaskFuncWithPinML", arg1, arg2, output);
}

bool BIFChainTest::TaskFuncWithPinML (UTL::PinML arg1, UTL::FloatS arg2, UTL::FloatS& output)
{
    //cout << "BIFChainTest::TaskFuncWithPinML pinml=" << arg1.GetText() << " value=" << arg2.GetText() << endl;
    output = arg2 * 5;
    return true;
}

#pragma UTL BIFGroupInstantiate BIFChainTest
BIFChainTest BIFChainTestInstance;

// testing TBD:
// -- add 20 param function test
// -- add test for other SV types
// 

TEST(Func1)
{
    IntM intArg, intArg2;
    intArg[SITE_1] = 0;
    intArg[SITE_2] = 1;
    intArg[SITE_3] = 2;
    intArg[SITE_4] = 3;
    intArg[SITE_5] = 4;
    intArg2[SITE_1] = 2;
    intArg2[SITE_2] = 2;
    intArg2[SITE_3] = 2;
    intArg2[SITE_4] = 2;
    intArg2[SITE_5] = 2;
    FloatM floatArg(6);
    FloatM outArg, outArg2;
    FloatM expect, expect2;
    expect[SITE_1] = 0;
    expect[SITE_2] = 12;
    expect[SITE_3] = 24;
    expect[SITE_4] = 36;
    expect[SITE_5] = 48;
    outArg[SITE_1] = expect2[SITE_1] = 5;
    outArg[SITE_2] = expect2[SITE_2] = 4;
    outArg[SITE_3] = expect2[SITE_3] = 3;
    outArg[SITE_4] = expect2[SITE_4] = 2;
    outArg[SITE_5] = expect2[SITE_5] = 1;
    BIFGroupTestInstance.ExternalAPIFunc1 (intArg, floatArg, intArg2, outArg, outArg2);
    //cout << "out=" << outArg.GetText() << " expect=" << expect.GetText() << endl;
    CHECK(outArg == expect);
    CHECK(outArg2 != expect2);
}

TEST(FuncWithPinML)
{
    FloatM floatArg(6);
    FloatM outArg;
    FloatM expect;
    PinML pinml;
    floatArg[SITE_1] = 0.1;
    floatArg[SITE_2] = 0.2;
    floatArg[SITE_3] = 0.3;
    floatArg[SITE_4] = 0.4;
    floatArg[SITE_5] = 0.5;
    expect[SITE_1] = 0.5;
    expect[SITE_2] = 1;
    expect[SITE_3] = 1.5;
    expect[SITE_4] = 2;
    expect[SITE_5] = 2.5;
    BIFChainTestInstance.ExternalAPIFuncWithPinML (pinml, floatArg, outArg);
    CHECK(outArg == expect);
}

TEST(Threads)
{
    IntM1D intM1D(10,10);
    UnsignedM2D unsignedM2D(10,10,5);
    IntS intS(0);

    // Should output an error - using multisite API inside MT BIF
    BIFGroupTestInstance.ExternalAPIFunc2(intM1D,unsignedM2D,intS);

    // Should verify there is no deadlock from calling a BIF from inside a BIF across multiple threads
    BIFGroupTestInstance.ExternalAPIFunc3(intM1D,unsignedM2D,intS);
    
    {
        IntM1D m1d;
        IntM2D m2d;
        IntM3D m3d;
        IntML ml;
        // Test array output arguments
        BIFGroupTestInstance.ExternalAPIFunc4(m1d,m2d,m3d,ml);

        IntM1D m1dExpected(2,1);
        IntM2D m2dExpected(2,3,2);
        IntM3D m3dExpected(2,3,4,3);

        CHECK_EQUAL(m1d, m1dExpected);
        CHECK_EQUAL(m2d, m2dExpected);
        CHECK_EQUAL(m3d, m3dExpected);

        for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
        {
            auto sl = ml[*si1];
            CHECK_EQUAL(sl[0], sl.GetSize());
        }
    }
    
    {
        UnsignedM1D m1d;
        UnsignedM2D m2d;
        UnsignedM3D m3d;
        UnsignedML ml;
        // Test array output arguments
        BIFGroupTestInstance.ExternalAPIFunc5(m1d,m2d,m3d,ml);

        UnsignedM1D m1dExpected(2,1);
        UnsignedM2D m2dExpected(2,3,2);
        UnsignedM3D m3dExpected(2,3,4,3);

        CHECK_EQUAL(m1d, m1dExpected);
        CHECK_EQUAL(m2d, m2dExpected);
        CHECK_EQUAL(m3d, m3dExpected);

        for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
        {
            auto sl = ml[*si1];
            CHECK_EQUAL(sl[0], sl.GetSize());
        }
    }
    
    {
        FloatM1D m1d;
        FloatM2D m2d;
        FloatM3D m3d;
        FloatML ml;
        // Test array output arguments
        BIFGroupTestInstance.ExternalAPIFunc6(m1d,m2d,m3d,ml);

        FloatM1D m1dExpected(2,1);
        FloatM2D m2dExpected(2,3,2);
        FloatM3D m3dExpected(2,3,4,3);

        CHECK_EQUAL(m1d, m1dExpected);
        CHECK_EQUAL(m2d, m2dExpected);
        CHECK_EQUAL(m3d, m3dExpected);

        for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
        {
            auto sl = ml[*si1];
            CHECK_EQUAL(sl[0], sl.GetSize());
        }
    }
    
    {
        StringM1D m1d;
        StringM2D m2d;
        StringM3D m3d;
        StringML ml;
        // Test array output arguments
        BIFGroupTestInstance.ExternalAPIFunc7(m1d,m2d,m3d,ml);

        StringM1D m1dExpected(2,"1");
        StringM2D m2dExpected(2,3,"2");
        StringM3D m3dExpected(2,3,4,"3");

        CHECK_EQUAL(m1d, m1dExpected);
        CHECK_EQUAL(m2d, m2dExpected);
        CHECK_EQUAL(m3d, m3dExpected);

        CHECK_EQUAL(ml, "SL");
    }
}

TEST(ResetException)
{
    IntM intArg;
    IntS outArg;
    // Create a Reset Exception during BIF execution
    BIFGroupTestInstance.ExternalResetExceptFunc (intArg, outArg);
}

TEST(UserCodeException)
{
    IntM intArg;
    IntS outArg;
    // Create a std exception during BIF execution
    BIFGroupTestInstance.ExternalUserExceptFunc (intArg, outArg);
}
