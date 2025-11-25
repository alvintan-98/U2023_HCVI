// *********************************************************************
// LTXFamilyUTlib.cpp
// Unit test code forLTXFamily class
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include "../CoreFamily.h"
#include <dlfcn.h>
#include <unistd.h>

class LocalMethod : public CoreFamily {
public:
    //    LocalMethod() { };
    TM_RETURN        Execute() { TM_RETURN local_result = TM_HAS_RESULT; 
                                 SetResult(TM_PASS); return local_result; }
    BoolM            ParamCheck() { return true; }
    TMResultM        FuncTestCallback() { return TM_PASS; }
};

LocalMethod LocalTestMethod;

TEST(RandomFunctions)
{
    FloatS1D desired_ratios(3);
    EnumS1D<TM_RESULT> desired_results(3);

    // test RandomizedTestResult function
    desired_ratios[0] = 50;
    desired_results[0] = TM_PASS;
    desired_ratios[1] = 25;
    desired_results[1] = TM_FAIL;
    desired_ratios[2] = 25;
    desired_results[2] = TM_PARAM_FAIL;
    TMResultM temp_resulta, temp_resultb;

    // check that different ratios generate different results
    temp_resulta = LocalTestMethod.RandomizedTestResult( true, TM_PASS, desired_ratios, desired_results);
    desired_ratios[0] = 5;
    temp_resultb = LocalTestMethod.RandomizedTestResult( true, TM_PASS, desired_ratios, desired_results);
    CHECK(temp_resulta.AnyNotEqual(temp_resultb));
    desired_ratios[1] = 2;
    temp_resulta = LocalTestMethod.RandomizedTestResult( true, TM_PASS, desired_ratios, desired_results);
    CHECK(temp_resulta.AnyNotEqual(temp_resultb));
    desired_ratios[2] = 0.3;
    temp_resulta = LocalTestMethod.RandomizedTestResult( true, TM_PASS, desired_ratios, desired_results);
    CHECK(temp_resulta.AnyNotEqual(temp_resultb));

    // check default behavior when disabled
    temp_resulta = LocalTestMethod.RandomizedTestResult( false, TM_PASS, desired_ratios, desired_results);
    CHECK_EQUAL(TM_PASS, temp_resulta);
    temp_resulta = LocalTestMethod.RandomizedTestResult( false, TM_NOTEST, desired_ratios, desired_results);
    CHECK_EQUAL(TM_NOTEST, temp_resulta);

    // check error conditions - all should generate an error and return the default value
    // Note: when the error reporting/handling BIFs are complete, this should be augmented to check
    // the error log for the correct error messages
    cout << "The following three errors are expected:" << endl;
    desired_ratios[1] = 0; // check element equal zero
    temp_resulta = LocalTestMethod.RandomizedTestResult( true, TM_PASS, desired_ratios, desired_results);
    CHECK_EQUAL(TM_PASS, temp_resulta);
    desired_ratios[1] = -3; // check negative element
    temp_resulta = LocalTestMethod.RandomizedTestResult( true, TM_PASS, desired_ratios, desired_results);
    CHECK_EQUAL(TM_PASS, temp_resulta);
    desired_ratios[1] = 3; 
    desired_ratios.Resize(4, SV_CONTENT_KEEP);
    desired_ratios[3] = 3; // check different numbers of elements
    temp_resulta = LocalTestMethod.RandomizedTestResult( true, TM_PASS, desired_ratios, desired_results);
    CHECK_EQUAL(TM_PASS, temp_resulta);

    // check RandomizedOffset function
    desired_ratios.Resize(3, SV_CONTENT_KEEP);
    FloatS1D desired_offsets(3);

    desired_ratios[0] = 50;
    desired_offsets[0] = 7.5;
    desired_ratios[1] = 25;
    desired_offsets[1] = 4.25;
    desired_ratios[2] = 25;
    desired_offsets[2] = 1.0;
    FloatM1D user_default(25);
    user_default = 5.0;
    FloatM1D temp_valuea(user_default.GetSize()), temp_valueb(user_default.GetSize());

    // check that different ratios generate different results
    temp_valuea = LocalTestMethod.RandomizedOffset( true, user_default, desired_ratios, desired_offsets);
    desired_ratios[0] = 5;
    temp_valueb = LocalTestMethod.RandomizedOffset( true, user_default, desired_ratios, desired_offsets);
    CHECK(temp_valuea.AnyNotEqual(temp_valueb));
    desired_ratios[1] = 2;
    temp_valuea = LocalTestMethod.RandomizedOffset( true, user_default, desired_ratios, desired_offsets);
    CHECK(temp_valuea.AnyNotEqual(temp_valueb));
    desired_ratios[2] = 0.3;
    temp_valuea = LocalTestMethod.RandomizedOffset( true, user_default, desired_ratios, desired_offsets);
    CHECK(temp_valuea.AnyNotEqual(temp_valueb));

    // check default behavior when disabled
    temp_valuea = LocalTestMethod.RandomizedOffset( false, user_default, desired_ratios, desired_offsets);
    CHECK_EQUAL(user_default, temp_valuea);

    // check error conditions - all should generate an error and return the default value
    // Note: when the error reporting/handling BIFs are complete, this should be augmented to check
    // the error log for the correct error messages
    cout << "The following three errors are expected:" << endl;
    desired_ratios[1] = 0; // check element equal zero
    temp_valuea = LocalTestMethod.RandomizedOffset( true, user_default, desired_ratios, desired_offsets);
    CHECK_EQUAL(5.0, temp_valuea);
    desired_ratios[1] = -3; // check negative element
    temp_valuea = LocalTestMethod.RandomizedOffset( true, user_default, desired_ratios, desired_offsets);
    CHECK_EQUAL(5.0, temp_valuea);
    desired_ratios[1] = 3; 
    desired_ratios.Resize(4, SV_CONTENT_KEEP);
    desired_ratios[3] = 3; // check different numbers of elements
    temp_valuea = LocalTestMethod.RandomizedOffset( true, user_default, desired_ratios, desired_offsets);
    CHECK_EQUAL(5.0, temp_valuea);

    // check RandomizedMultiple function
    desired_ratios.Resize(3, SV_CONTENT_KEEP);
    FloatS1D desired_multiples(3);

    desired_ratios[0] = 50;
    desired_multiples[0] = 4.75;
    desired_ratios[1] = 25;
    desired_multiples[1] = 3.33;
    desired_ratios[2] = 25;
    desired_multiples[2] = 2.25;
    user_default = 2.0;

    // check that different ratios generate different results
    temp_valuea = LocalTestMethod.RandomizedMultiple( true, user_default, desired_ratios, desired_multiples);
    desired_ratios[0] = 5;
    temp_valueb = LocalTestMethod.RandomizedMultiple( true, user_default, desired_ratios, desired_multiples);
    CHECK(temp_valuea.AnyNotEqual(temp_valueb));
    desired_ratios[1] = 2;
    temp_valuea = LocalTestMethod.RandomizedMultiple( true, user_default, desired_ratios, desired_multiples);
    CHECK(temp_valuea.AnyNotEqual(temp_valueb));
    desired_ratios[2] = 0.3;
    temp_valuea = LocalTestMethod.RandomizedMultiple( true, user_default, desired_ratios, desired_multiples);
    CHECK(temp_valuea.AnyNotEqual(temp_valueb));

    // check default behavior when disabled
    temp_valuea = LocalTestMethod.RandomizedMultiple( false, user_default, desired_ratios, desired_multiples);
    CHECK_EQUAL(user_default, temp_valuea);

    // check error conditions - all should generate an error and return the default value
    // Note: when the error reporting/handling BIFs are complete, this should be augmented to check
    // the error log for the correct error messages
    cout << "The following three errors are expected:" << endl;
    desired_ratios[1] = 0; // check element equal zero
    temp_valuea = LocalTestMethod.RandomizedMultiple( true, user_default, desired_ratios, desired_multiples);
    CHECK_EQUAL(2.0, temp_valuea);
    desired_ratios[1] = -3; // check negative element
    temp_valuea = LocalTestMethod.RandomizedMultiple( true, user_default, desired_ratios, desired_multiples);
    CHECK_EQUAL(2.0, temp_valuea);
    desired_ratios[1] = 3; 
    desired_ratios.Resize(4, SV_CONTENT_KEEP);
    desired_ratios[3] = 3; // check different numbers of elements
    temp_valuea = LocalTestMethod.RandomizedMultiple( true, user_default, desired_ratios, desired_multiples);
    CHECK_EQUAL(2.0, temp_valuea);

}

// ***************************************************************************** 
bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[1] = SITE_2;
    arr1[2] = SITE_3;
    arr1[3] = SITE_4;
    arr1[4] = SITE_5;
    arr1[5] = SITE_6;
    arr1[6] = SITE_7;
    arr1[7] = SITE_8;
    utl_Sites::SetLoadedSites(arr1, 8);

    return true;
}
