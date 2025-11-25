////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include <boost/assign/list_of.hpp>
#include <boost/array.hpp>
#include <boost/timer/timer.hpp>
#include <sstream>
#include <stdexcept>

#include "unit_test/LtxSutMacros.h"
#include "BaseObjSupport.h"
#include "Unison.h"

// If unison errors are made to act like runtime in unit tests,
// make this do a test to enforce an exception was thrown:
#define REQUIRE_EXCEPTION(stmt) \
    stmt;

extern void ShmooDataTestSetup(UTL::ShmooData & data, boost::array<unsigned,4> const & dims, unsigned axisCount, std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > const & results);

TEST(ShmooDataResults)
{
    PinML pins1("P00 + P01");
    PinML pins2("P01 + P02");

    UTL::ShmooData data;

    // pins, x, y, z
    // pins is total # of pin indices
    // ie, if you have 2 pins, the value will be 3: -1, 0, 1 (where -1 is the allpins group which always exists)

    boost::array<unsigned,4> dims = {{3,1,2,1}};
    typedef std::pair<std::string,UTL::ShmooData::VALUE_TYPE> pair_type;
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results = boost::assign::list_of
        (pair_type("IntM Results", UTL::ShmooData::VALUE_IntM))
        (pair_type("IntM1D Results", UTL::ShmooData::VALUE_IntM1D))
        (pair_type("UnsignedM Results", UTL::ShmooData::VALUE_UnsignedM))
        (pair_type("UnsignedM1D Results", UTL::ShmooData::VALUE_UnsignedM1D))
        (pair_type("FloatM Results", UTL::ShmooData::VALUE_FloatM))
        (pair_type("FloatM1D Results", UTL::ShmooData::VALUE_FloatM1D))
        (pair_type("TMResultM Results", UTL::ShmooData::VALUE_TMResultM))
        (pair_type("TMResultM1D Results", UTL::ShmooData::VALUE_TMResultM1D));

    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > expectedResults;
    expectedResults.push_back(pair_type("Test Result", UTL::ShmooData::VALUE_TMResultM));
    expectedResults.insert(expectedResults.end(), results.begin(), results.end());

    ShmooDataTestSetup(data, dims, 2, results);

    CHECK_EQUAL(UTL::ActiveSites, data.GetSitesList());

    CHECK_EQUAL(1, data.GetMaxPinIndex());
    CHECK_EQUAL(0, data.GetMaxAxisCoordinate(0));
    CHECK_EQUAL(1, data.GetMaxAxisCoordinate(1));
    CHECK_EQUAL(0, data.GetMaxAxisCoordinate(2));

    CHECK_EQUAL(2, data.GetNumberOfAxes());

    CHECK_EQUAL(-1,data.GetPinIndex());
    data.SetPinIndex(1);
    CHECK_EQUAL(1,data.GetPinIndex());

    CHECK_EQUAL(expectedResults.size(), data.GetResultCount());
    for(size_t it = 0; it < data.GetResultCount(); ++it)
    {
        pair_type const & expected = expectedResults[it];
        CHECK_EQUAL(expected.first, data.GetResultName(it));
        CHECK_EQUAL(expected.second, data.GetResultType(it));

        CHECK_EQUAL(it, data.GetResultIndex(expected.first.c_str()));
    }

    data.SetValue(0, TMResultM(TM_NOTEST));
    data.SetValue(1, IntM(6));
    data.SetValue(2, IntM1D(2,5));
    data.SetValue(3, UnsignedM(4));
    data.SetValue(4, UnsignedM1D(2,3));
    data.SetValue(5, FloatM(2));
    data.SetValue(6, FloatM1D(2,1));
    data.SetValue(7, TMResultM(TM_PARAM_FAIL));
    data.SetValue(8, TMResultM1D(2,TM_PASS));

    data.SetPins(1, pins1);
    data.SetPins(2, pins2);

    CHECK_EQUAL(pins1, data.GetPins(1));
    CHECK_EQUAL(pins2, data.GetPins(2));

    REQUIRE_EXCEPTION(data.SetValue(2, IntM1D(3)));

    CHECK_EQUAL(TMResultM(TM_NOTEST),       data.GetValue(0,0,0,0,1));
    CHECK_EQUAL(IntM(6),                    data.GetValue(1,0,0,0,1));
    CHECK_EQUAL(IntM1D(2,5),                data.GetValue(2,0,0,0,1));
    CHECK_EQUAL(UnsignedM(4),               data.GetValue(3,0,0,0,1));
    CHECK_EQUAL(UnsignedM1D(2,3),           data.GetValue(4,0,0,0,1));
    CHECK_EQUAL(FloatM(2),                  data.GetValue(5,0,0,0,1));
    CHECK_EQUAL(FloatM1D(2,1),              data.GetValue(6,0,0,0,1));
    CHECK_EQUAL(TMResultM(TM_PARAM_FAIL),   data.GetValue(7,0,0,0,1));
    CHECK_EQUAL(TMResultM1D(2,TM_PASS),     data.GetValue(8,0,0,0,1));

    CHECK(data.IsValueValid(0,0,0,0,1));
    CHECK(data.IsValueValid(1,0,0,0,1));
    CHECK(data.IsValueValid(2,0,0,0,1));
    CHECK(data.IsValueValid(3,0,0,0,1));
    CHECK(data.IsValueValid(4,0,0,0,1));
    CHECK(data.IsValueValid(5,0,0,0,1));
    CHECK(data.IsValueValid(6,0,0,0,1));
    CHECK(data.IsValueValid(7,0,0,0,1));
    CHECK(data.IsValueValid(8,0,0,0,1));

    CHECK(data.IsValueValid(0,SITE_1,0,0,0,1));
    CHECK(data.IsValueValid(1,SITE_1,0,0,0,1));
    CHECK(data.IsValueValid(2,SITE_1,0,0,0,1));
    CHECK(data.IsValueValid(3,SITE_1,0,0,0,1));
    CHECK(data.IsValueValid(4,SITE_1,0,0,0,1));
    CHECK(data.IsValueValid(5,SITE_1,0,0,0,1));
    CHECK(data.IsValueValid(6,SITE_1,0,0,0,1));
    CHECK(data.IsValueValid(7,SITE_1,0,0,0,1));
    CHECK(data.IsValueValid(8,SITE_1,0,0,0,1));

    CHECK_EQUAL(UTL::UTL_VOID,   data.GetValue(0,0,0,0,0));
    CHECK_EQUAL(UTL::UTL_VOID,   data.GetValue(1,0,0,0,0));
    CHECK_EQUAL(UTL::UTL_VOID,   data.GetValue(2,0,0,0,0));
    CHECK_EQUAL(UTL::UTL_VOID,   data.GetValue(3,0,0,0,0));
    CHECK_EQUAL(UTL::UTL_VOID,   data.GetValue(4,0,0,0,0));
    CHECK_EQUAL(UTL::UTL_VOID,   data.GetValue(5,0,0,0,0));
    CHECK_EQUAL(UTL::UTL_VOID,   data.GetValue(6,0,0,0,0));
    CHECK_EQUAL(UTL::UTL_VOID,   data.GetValue(7,0,0,0,0));
    CHECK_EQUAL(UTL::UTL_VOID,   data.GetValue(8,0,0,0,0));

    CHECK(!data.IsValueValid(0,0,0,0,0));
    CHECK(!data.IsValueValid(1,0,0,0,0));
    CHECK(!data.IsValueValid(2,0,0,0,0));
    CHECK(!data.IsValueValid(3,0,0,0,0));
    CHECK(!data.IsValueValid(4,0,0,0,0));
    CHECK(!data.IsValueValid(5,0,0,0,0));
    CHECK(!data.IsValueValid(6,0,0,0,0));
    CHECK(!data.IsValueValid(7,0,0,0,0));
    CHECK(!data.IsValueValid(8,0,0,0,0));

    CHECK(!data.IsValueValid(0,SITE_1,0,0,0,0));
    CHECK(!data.IsValueValid(1,SITE_1,0,0,0,0));
    CHECK(!data.IsValueValid(2,SITE_1,0,0,0,0));
    CHECK(!data.IsValueValid(3,SITE_1,0,0,0,0));
    CHECK(!data.IsValueValid(4,SITE_1,0,0,0,0));
    CHECK(!data.IsValueValid(5,SITE_1,0,0,0,0));
    CHECK(!data.IsValueValid(6,SITE_1,0,0,0,0));
    CHECK(!data.IsValueValid(7,SITE_1,0,0,0,0));
    CHECK(!data.IsValueValid(8,SITE_1,0,0,0,0));

    // Units
    {
        CHECK_EQUAL("", data.GetResultUnits(5));
        CHECK_EQUAL("", data.GetResultUnits(6));
        FloatM m(2);
        FloatM1D m1d(2,1);
        m.SetUnits("s");
        m1d.SetUnits("v");
        data.SetValue(5, m);
        data.SetValue(6, m1d);

        CHECK_EQUAL("s", data.GetValue(5,0,0,0,1).GetFloatM().GetUnits());
        CHECK_EQUAL("v", data.GetValue(6,0,0,0,1).GetFloatM1D().GetUnits());
        CHECK_EQUAL("s", data.GetResultUnits(5));
        CHECK_EQUAL("v", data.GetResultUnits(6));

        data.SetResultUnits(5, "m");
        CHECK_EQUAL("m", data.GetValue(5,0,0,0,1).GetFloatM().GetUnits());
        CHECK_EQUAL("m", data.GetResultUnits(5));
    }

    data.AddTransition(SITE_1, 0, 0, 0);
    
    REQUIRE_EXCEPTION(data.SetResultUnits(0, "m"));
    CHECK_EQUAL("", data.GetResultUnits(0));
    REQUIRE_EXCEPTION(data.SetResultUnits(9, "m"));
    CHECK_EQUAL("", data.GetResultUnits(9));

    // return pin index to -1
    data.SetPinIndex(-1);
    data.SetErrorMessage("Error");
    CHECK_EQUAL("Error", data.GetErrorMessage(SITE_1, 0));
    CHECK_EQUAL("Error", data.GetErrorMessage(SITE_2, 0));
    CHECK_EQUAL("Error", data.GetErrorMessage(SITE_3, 0));
    CHECK_EQUAL("Error", data.GetErrorMessage(SITE_4, 0));
    CHECK_EQUAL("Error", data.GetErrorMessage(SITE_5, 0));
    data.SetPinIndex(1);

    // Use separate scopes as it makes debugging any copy construction issues easier
    // to find with valgrind, etc.
    {
        UTL::ShmooData dataCopy1(data);
        {
            UTL::ShmooData dataCopy2 = dataCopy1;
            {
                UTL::ShmooData dataCopy3;
                dataCopy3 = dataCopy2;

                // Ensure the copies match the original data

                // GetValue
                CHECK_EQUAL(TMResultM(TM_NOTEST),       dataCopy1.GetValue(0,0,0,0,1));
                CHECK_EQUAL(IntM(6),                    dataCopy1.GetValue(1,0,0,0,1));
                CHECK_EQUAL(IntM1D(2,5),                dataCopy1.GetValue(2,0,0,0,1));
                CHECK_EQUAL(UnsignedM(4),               dataCopy1.GetValue(3,0,0,0,1));
                CHECK_EQUAL(UnsignedM1D(2,3),           dataCopy1.GetValue(4,0,0,0,1));
                CHECK_EQUAL(FloatM(2),                  dataCopy1.GetValue(5,0,0,0,1));
                CHECK_EQUAL(FloatM1D(2,1),              dataCopy1.GetValue(6,0,0,0,1));
                CHECK_EQUAL(TMResultM(TM_PARAM_FAIL),   dataCopy1.GetValue(7,0,0,0,1));
                CHECK_EQUAL(TMResultM1D(2,TM_PASS),     dataCopy1.GetValue(8,0,0,0,1));

                CHECK_EQUAL(TMResultM(TM_NOTEST),       dataCopy2.GetValue(0,0,0,0,1));
                CHECK_EQUAL(IntM(6),                    dataCopy2.GetValue(1,0,0,0,1));
                CHECK_EQUAL(IntM1D(2,5),                dataCopy2.GetValue(2,0,0,0,1));
                CHECK_EQUAL(UnsignedM(4),               dataCopy2.GetValue(3,0,0,0,1));
                CHECK_EQUAL(UnsignedM1D(2,3),           dataCopy2.GetValue(4,0,0,0,1));
                CHECK_EQUAL(FloatM(2),                  dataCopy2.GetValue(5,0,0,0,1));
                CHECK_EQUAL(FloatM1D(2,1),              dataCopy2.GetValue(6,0,0,0,1));
                CHECK_EQUAL(TMResultM(TM_PARAM_FAIL),   dataCopy2.GetValue(7,0,0,0,1));
                CHECK_EQUAL(TMResultM1D(2,TM_PASS),     dataCopy2.GetValue(8,0,0,0,1));

                CHECK_EQUAL(TMResultM(TM_NOTEST),       dataCopy3.GetValue(0,0,0,0,1));
                CHECK_EQUAL(IntM(6),                    dataCopy3.GetValue(1,0,0,0,1));
                CHECK_EQUAL(IntM1D(2,5),                dataCopy3.GetValue(2,0,0,0,1));
                CHECK_EQUAL(UnsignedM(4),               dataCopy3.GetValue(3,0,0,0,1));
                CHECK_EQUAL(UnsignedM1D(2,3),           dataCopy3.GetValue(4,0,0,0,1));
                CHECK_EQUAL(FloatM(2),                  dataCopy3.GetValue(5,0,0,0,1));
                CHECK_EQUAL(FloatM1D(2,1),              dataCopy3.GetValue(6,0,0,0,1));
                CHECK_EQUAL(TMResultM(TM_PARAM_FAIL),   dataCopy3.GetValue(7,0,0,0,1));
                CHECK_EQUAL(TMResultM1D(2,TM_PASS),     dataCopy3.GetValue(8,0,0,0,1));

                // Pins

                CHECK_EQUAL(pins1, dataCopy1.GetPins(1));
                CHECK_EQUAL(pins2, dataCopy1.GetPins(2));

                CHECK_EQUAL(pins1, dataCopy2.GetPins(1));
                CHECK_EQUAL(pins2, dataCopy2.GetPins(2));

                CHECK_EQUAL(pins1, dataCopy3.GetPins(1));
                CHECK_EQUAL(pins2, dataCopy3.GetPins(2));

                // Transitions
                CHECK_EQUAL(1, data.GetNumberOfTransitions(SITE_1, 0, 0));
                CHECK_EQUAL(0, data.GetNumberOfTransitions(SITE_2, 0, 0));
                CHECK_EQUAL(0, data.GetTransitionCoordinate(0, SITE_1, 0, 0));

                CHECK_EQUAL(1, dataCopy1.GetNumberOfTransitions(SITE_1, 0, 0));
                CHECK_EQUAL(0, dataCopy1.GetNumberOfTransitions(SITE_2, 0, 0));
                CHECK_EQUAL(0, dataCopy1.GetTransitionCoordinate(0, SITE_1, 0, 0));

                CHECK_EQUAL(1, dataCopy2.GetNumberOfTransitions(SITE_1, 0, 0));
                CHECK_EQUAL(0, dataCopy2.GetNumberOfTransitions(SITE_2, 0, 0));
                CHECK_EQUAL(0, dataCopy2.GetTransitionCoordinate(0, SITE_1, 0, 0));

                CHECK_EQUAL(1, dataCopy3.GetNumberOfTransitions(SITE_1, 0, 0));
                CHECK_EQUAL(0, dataCopy3.GetNumberOfTransitions(SITE_2, 0, 0));
                CHECK_EQUAL(0, dataCopy3.GetTransitionCoordinate(0, SITE_1, 0, 0));

                data.AddTransition(SITE_1, 1, 0, 0);

                CHECK_EQUAL(2, data.GetNumberOfTransitions(SITE_1, 0, 0));
                CHECK_EQUAL(0, data.GetNumberOfTransitions(SITE_2, 0, 0));
                CHECK_EQUAL(0, data.GetTransitionCoordinate(0, SITE_1, 0, 0));
                CHECK_EQUAL(1, data.GetTransitionCoordinate(1, SITE_1, 0, 0));

                CHECK_EQUAL(1, dataCopy1.GetNumberOfTransitions(SITE_1, 0, 0));
                CHECK_EQUAL(0, dataCopy1.GetNumberOfTransitions(SITE_2, 0, 0));
                CHECK_EQUAL(0, dataCopy1.GetTransitionCoordinate(0, SITE_1, 0, 0));

                CHECK_EQUAL(1, dataCopy2.GetNumberOfTransitions(SITE_1, 0, 0));
                CHECK_EQUAL(0, dataCopy2.GetNumberOfTransitions(SITE_2, 0, 0));
                CHECK_EQUAL(0, dataCopy2.GetTransitionCoordinate(0, SITE_1, 0, 0));

                CHECK_EQUAL(1, dataCopy3.GetNumberOfTransitions(SITE_1, 0, 0));
                CHECK_EQUAL(0, dataCopy3.GetNumberOfTransitions(SITE_2, 0, 0));
                CHECK_EQUAL(0, dataCopy3.GetTransitionCoordinate(0, SITE_1, 0, 0));

                // Errors
                CHECK_EQUAL("Error", std::string(data.GetErrorMessage(SITE_1, 0, 0, 0)));
                CHECK_EQUAL("Error", std::string(dataCopy1.GetErrorMessage(SITE_1, 0, 0, 0)));
                CHECK_EQUAL("Error", std::string(dataCopy2.GetErrorMessage(SITE_1, 0, 0, 0)));
                CHECK_EQUAL("Error", std::string(dataCopy3.GetErrorMessage(SITE_1, 0, 0, 0)));

                data.SetPinIndex(-1);
                data.SetErrorMessage("Error1");
                data.SetAxisCoordinate(1,1);
                data.SetErrorMessage("Error2");
                data.SetPinIndex(1);

                CHECK_EQUAL("Error1", std::string(data.GetErrorMessage(SITE_1, 0, 0, 0)));
                CHECK_EQUAL("Error2", std::string(data.GetErrorMessage(SITE_1, 0, 1, 0)));
                CHECK_EQUAL("Error", std::string(dataCopy1.GetErrorMessage(SITE_1, 0, 0, 0)));
                CHECK_EQUAL("Error", std::string(dataCopy2.GetErrorMessage(SITE_1, 0, 0, 0)));
                CHECK_EQUAL("Error", std::string(dataCopy3.GetErrorMessage(SITE_1, 0, 0, 0)));
                REQUIRE_EXCEPTION(dataCopy1.GetErrorMessage(SITE_1, 0, 1, 0));
                REQUIRE_EXCEPTION(dataCopy2.GetErrorMessage(SITE_1, 0, 1, 0));
                REQUIRE_EXCEPTION(dataCopy3.GetErrorMessage(SITE_1, 0, 1, 0));

                // Axis
                data.SetAxisCoordinate(0,0);
                data.SetAxisCoordinate(1,0);
                CHECK_EQUAL(0, data.GetAxisCoordinate(0));
                CHECK_EQUAL(0, data.GetAxisCoordinate(1));
                data.SetPinIndex(0);
                CHECK_EQUAL(0,data.GetPinIndex());

                // Ensure the copies did not change
                CHECK_EQUAL(1,dataCopy1.GetPinIndex());
                CHECK_EQUAL(1,dataCopy2.GetPinIndex());
                CHECK_EQUAL(1,dataCopy3.GetPinIndex());
                data.SetPinIndex(-1);

                // SetValue on original
                data.SetValue(0, TMResultM(TM_PASS));
                data.SetValue(1, IntM(1));
                data.SetValue(2, IntM1D(2,2));
                data.SetValue(3, UnsignedM(3));
                data.SetValue(4, UnsignedM1D(2,4));
                data.SetValue(5, FloatM(5));
                data.SetValue(6, FloatM1D(2,6));
                data.SetValue(7, TMResultM(TM_FAIL));
                data.SetValue(8, TMResultM1D(2,TM_PASS));

                CHECK_EQUAL(TMResultM(TM_PASS),     data.GetValue(0));
                CHECK_EQUAL(IntM(1),                data.GetValue(1));
                CHECK_EQUAL(IntM1D(2,2),            data.GetValue(2));
                CHECK_EQUAL(UnsignedM(3),           data.GetValue(3));
                CHECK_EQUAL(UnsignedM1D(2,4),       data.GetValue(4));
                CHECK_EQUAL(FloatM(5),              data.GetValue(5));
                CHECK_EQUAL(FloatM1D(2,6),          data.GetValue(6));
                CHECK_EQUAL(TMResultM(TM_FAIL),     data.GetValue(7));
                CHECK_EQUAL(TMResultM1D(2,TM_PASS), data.GetValue(8));

                // Ensure the copies did not change
                CHECK_EQUAL(TMResultM(TM_NOTEST),       dataCopy1.GetValue(0,0,0,0,1));
                CHECK_EQUAL(IntM(6),                    dataCopy1.GetValue(1,0,0,0,1));
                CHECK_EQUAL(IntM1D(2,5),                dataCopy1.GetValue(2,0,0,0,1));
                CHECK_EQUAL(UnsignedM(4),               dataCopy1.GetValue(3,0,0,0,1));
                CHECK_EQUAL(UnsignedM1D(2,3),           dataCopy1.GetValue(4,0,0,0,1));
                CHECK_EQUAL(FloatM(2),                  dataCopy1.GetValue(5,0,0,0,1));
                CHECK_EQUAL(FloatM1D(2,1),              dataCopy1.GetValue(6,0,0,0,1));
                CHECK_EQUAL(TMResultM(TM_PARAM_FAIL),   dataCopy1.GetValue(7,0,0,0,1));
                CHECK_EQUAL(TMResultM1D(2,TM_PASS),     dataCopy1.GetValue(8,0,0,0,1));

                CHECK_EQUAL(TMResultM(TM_NOTEST),       dataCopy2.GetValue(0,0,0,0,1));
                CHECK_EQUAL(IntM(6),                    dataCopy2.GetValue(1,0,0,0,1));
                CHECK_EQUAL(IntM1D(2,5),                dataCopy2.GetValue(2,0,0,0,1));
                CHECK_EQUAL(UnsignedM(4),               dataCopy2.GetValue(3,0,0,0,1));
                CHECK_EQUAL(UnsignedM1D(2,3),           dataCopy2.GetValue(4,0,0,0,1));
                CHECK_EQUAL(FloatM(2),                  dataCopy2.GetValue(5,0,0,0,1));
                CHECK_EQUAL(FloatM1D(2,1),              dataCopy2.GetValue(6,0,0,0,1));
                CHECK_EQUAL(TMResultM(TM_PARAM_FAIL),   dataCopy2.GetValue(7,0,0,0,1));
                CHECK_EQUAL(TMResultM1D(2,TM_PASS),     dataCopy2.GetValue(8,0,0,0,1));

                CHECK_EQUAL(TMResultM(TM_NOTEST),       dataCopy3.GetValue(0,0,0,0,1));
                CHECK_EQUAL(IntM(6),                    dataCopy3.GetValue(1,0,0,0,1));
                CHECK_EQUAL(IntM1D(2,5),                dataCopy3.GetValue(2,0,0,0,1));
                CHECK_EQUAL(UnsignedM(4),               dataCopy3.GetValue(3,0,0,0,1));
                CHECK_EQUAL(UnsignedM1D(2,3),           dataCopy3.GetValue(4,0,0,0,1));
                CHECK_EQUAL(FloatM(2),                  dataCopy3.GetValue(5,0,0,0,1));
                CHECK_EQUAL(FloatM1D(2,1),              dataCopy3.GetValue(6,0,0,0,1));
                CHECK_EQUAL(TMResultM(TM_PARAM_FAIL),   dataCopy3.GetValue(7,0,0,0,1));
                CHECK_EQUAL(TMResultM1D(2,TM_PASS),     dataCopy3.GetValue(8,0,0,0,1));

                data.AddResult("CloneTest", ShmooData::VALUE_TMResultM);
                CHECK_EQUAL(expectedResults.size()+1, data.GetResultCount());

                data.Cleanup();
                CHECK_EQUAL(0, data.GetResultCount());
                CHECK_EQUAL(expectedResults.size(), dataCopy1.GetResultCount());
                dataCopy1.Cleanup();
                CHECK_EQUAL(0, dataCopy1.GetResultCount());
                CHECK_EQUAL(expectedResults.size(), dataCopy2.GetResultCount());
                dataCopy2.Cleanup();
                CHECK_EQUAL(0, dataCopy2.GetResultCount());
                CHECK_EQUAL(expectedResults.size(), dataCopy3.GetResultCount());

                CHECK_EQUAL(TMResultM(TM_NOTEST),       dataCopy3.GetValue(0,0,0,0,1));
                CHECK_EQUAL(IntM(6),                    dataCopy3.GetValue(1,0,0,0,1));
                CHECK_EQUAL(IntM1D(2,5),                dataCopy3.GetValue(2,0,0,0,1));
                CHECK_EQUAL(UnsignedM(4),               dataCopy3.GetValue(3,0,0,0,1));
                CHECK_EQUAL(UnsignedM1D(2,3),           dataCopy3.GetValue(4,0,0,0,1));
                CHECK_EQUAL(FloatM(2),                  dataCopy3.GetValue(5,0,0,0,1));
                CHECK_EQUAL(FloatM1D(2,1),              dataCopy3.GetValue(6,0,0,0,1));
                CHECK_EQUAL(TMResultM(TM_PARAM_FAIL),   dataCopy3.GetValue(7,0,0,0,1));
                CHECK_EQUAL(TMResultM1D(2,TM_PASS),     dataCopy3.GetValue(8,0,0,0,1));
            }
        }
    }
}

TEST(ShmooData)
{
    UTL::ShmooData data;
    boost::array<unsigned,4> dims = {{2,6,4,2}};
    typedef std::pair<std::string,UTL::ShmooData::VALUE_TYPE> pair_type;
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results = boost::assign::list_of
        (pair_type("UnsignedM1D Results", UTL::ShmooData::VALUE_UnsignedM1D))
        (pair_type("IntM Results", UTL::ShmooData::VALUE_IntM))
        (pair_type("IntM1D Results", UTL::ShmooData::VALUE_IntM1D));
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > expectedResults;
    expectedResults.push_back(pair_type("Test Result", UTL::ShmooData::VALUE_TMResultM));
    expectedResults.insert(expectedResults.end(), results.begin(), results.end());

    ShmooDataTestSetup(data, dims, 3, results);

    CHECK_EQUAL(UTL::ActiveSites, data.GetSitesList());

    CHECK_EQUAL(4, data.GetResultCount());
    for(size_t it = 0; it < data.GetResultCount(); ++it)
    {
        pair_type const & expected = expectedResults[it];
        CHECK_EQUAL(expected.first, data.GetResultName(it));
        CHECK_EQUAL(expected.second, data.GetResultType(it));

        CHECK_EQUAL(it, data.GetResultIndex(expected.first.c_str()));
    }


    CHECK(!data.IsValueValid(0,0));

    {
        const int * start = NULL, * stop = NULL;
        REQUIRE_EXCEPTION(data.GetIntValue(2,SITE_1,0));
        REQUIRE_EXCEPTION(data.GetIntArrayValue(start, stop, 3, SITE_1, 0));
    }

    {
        data.SetValue(2, IntM(UTL_VOID));
        REQUIRE_EXCEPTION(data.GetIntValue(2,SITE_1,0,0,0));

        IntM val;
        val[SITE_1] = UTL_VOID;
        val[SITE_2] = UTL_VOID;
        val[SITE_3] = UTL_VOID;
        val[SITE_4] = UTL_VOID;
        val[SITE_5] = UTL_VOID;
        data.SetValue(2, val);
        REQUIRE_EXCEPTION(data.GetIntValue(2,SITE_1,0,0,0));
    }

    {
        const int * start = NULL, * stop = NULL;
        data.SetValue(3, IntM1D(UTL_VOID));
        REQUIRE_EXCEPTION(data.GetIntArrayValue(start, stop, 3, SITE_1, 0));

        IntM1D val(5,0);
        val[SITE_1] = UTL_VOID;
        val[SITE_2] = UTL_VOID;
        val[SITE_3] = UTL_VOID;
        val[SITE_4] = UTL_VOID;
        val[SITE_5] = UTL_VOID;
        data.SetValue(3, val);
        REQUIRE_EXCEPTION(data.GetIntArrayValue(start, stop, 3, SITE_1, 0));
    }


    CHECK_EQUAL(0, data.GetMaxPinIndex());
    CHECK_EQUAL(5, data.GetMaxAxisCoordinate(0));
    CHECK_EQUAL(3, data.GetMaxAxisCoordinate(1));
    CHECK_EQUAL(1, data.GetMaxAxisCoordinate(2));
    UnsignedM Xaxis,Yaxis,Zaxis;
    Xaxis[SITE_1] = 0;
    Xaxis[SITE_2] = 1;
    Xaxis[SITE_3] = 2;
    Xaxis[SITE_4] = 3;
    Xaxis[SITE_5] = 4;

    Yaxis[SITE_1] = 0;
    Yaxis[SITE_2] = 1;
    Yaxis[SITE_3] = 2;
    Yaxis[SITE_4] = 3;
    Yaxis[SITE_5] = 2;

    Zaxis[SITE_1] = 0;
    Zaxis[SITE_2] = 1;
    Zaxis[SITE_3] = 0;
    Zaxis[SITE_4] = 1;
    Zaxis[SITE_5] = 0;

    data.SetAxisCoordinate(0,Xaxis);
    data.SetAxisCoordinate(1,Yaxis);
    data.SetAxisCoordinate(2,Zaxis);

    TMResultM pass;
    pass[SITE_1] = TM_PASS;
    pass[SITE_2] = TM_FAIL;
    pass[SITE_3] = TM_NOTEST;
    pass[SITE_4] = TM_PARAM_FAIL;
    pass[SITE_5] = TM_REPAIRABLE;

    data.SetValue(0, pass);

    UnsignedM1D m1d(2);
    m1d[SITE_1][0] = 11;
    m1d[SITE_1][1] = 12;
    m1d[SITE_2][0] = 21;
    m1d[SITE_2][1] = 22;
    m1d[SITE_3][0] = 31;
    m1d[SITE_3][1] = 32;
    m1d[SITE_4][0] = 41;
    m1d[SITE_4][1] = 42;
    m1d[SITE_5][0] = 51;
    m1d[SITE_5][1] = 52;

    data.SetValue(1, m1d);

    CHECK_EQUAL(TM_PASS,        data.GetTestResultValue(0, SITE_1, 0, 0, 0));
    CHECK_EQUAL(TM_FAIL,        data.GetTestResultValue(0, SITE_2, 1, 1, 1));
    CHECK_EQUAL(TM_NOTEST,      data.GetTestResultValue(0, SITE_3, 2, 2, 0));
    CHECK_EQUAL(TM_PARAM_FAIL,  data.GetTestResultValue(0, SITE_4, 3, 3, 1));
    CHECK_EQUAL(TM_REPAIRABLE,  data.GetTestResultValue(0, SITE_5, 4, 2, 0));

    const unsigned * start = NULL, * stop = NULL;

    data.GetUnsignedArrayValue(start, stop, 1, SITE_1, 0, 0, 0);
    CHECK_EQUAL(2, stop - start);
    CHECK_EQUAL(11, start[0]);
    CHECK_EQUAL(12, start[1]);
    data.GetUnsignedArrayValue(start, stop, 1, SITE_2, 1, 1, 1);
    CHECK_EQUAL(2, stop - start);
    CHECK_EQUAL(21, start[0]);
    CHECK_EQUAL(22, start[1]);
    data.GetUnsignedArrayValue(start, stop, 1, SITE_3, 2, 2, 0);
    CHECK_EQUAL(2, stop - start);
    CHECK_EQUAL(31, start[0]);
    CHECK_EQUAL(32, start[1]);
    data.GetUnsignedArrayValue(start, stop, 1, SITE_4, 3, 3, 1);
    CHECK_EQUAL(2, stop - start);
    CHECK_EQUAL(41, start[0]);
    CHECK_EQUAL(42, start[1]);
    data.GetUnsignedArrayValue(start, stop, 1, SITE_5, 4, 2, 0);
    CHECK_EQUAL(2, stop - start);
    CHECK_EQUAL(51, start[0]);
    CHECK_EQUAL(52, start[1]);

    {
        BasicVar result = data.GetValue(1, 0, 0, 0);
        UnsignedM1D const & um1d = reinterpret_cast<UnsignedM1D const&>(result);
        UnsignedM1D um1d2 = data.GetValue(1, 0, 0, 0).GetUnsignedM1D();

        unsigned vals[] = {11,12};
        UnsignedS1D s1d(vals);
        CHECK_EQUAL(s1d, um1d[SITE_1]);
        CHECK_EQUAL(s1d, um1d2[SITE_1]);
        // SITE 2 should be VOID because the Axis didn't assign it a value
        CHECK_EQUAL(UTL_VOID, um1d[SITE_2]);
        CHECK_EQUAL(UTL_VOID, um1d2[SITE_2]);

        CHECK(data.IsValueValid(1,SITE_1,0,0,0,data.GetPinIndex()));
        CHECK(!data.IsValueValid(1,SITE_2,0,0,0,data.GetPinIndex()));
    }

    for(size_t x = 0; x < dims[1]; ++x)
    {
        data.SetAxisCoordinate (0, x);
        std::stringstream istrm; istrm << x;
        for(size_t y = 0; y < dims[2]; ++y)
        {
            data.SetAxisCoordinate (1, y);
            std::stringstream jstrm; jstrm << istrm.str() << "," << y;
            for(size_t z = 0; z < dims[3]; ++z)
            {
                data.SetAxisCoordinate (2, z);
                std::stringstream kstrm; kstrm << jstrm.str() << "," << z;
                data.SetErrorMessage(kstrm.str().c_str());
            }
        }
    }

    for(size_t x = 0; x < dims[1]; ++x)
    {
        std::stringstream istrm; istrm << x;
        for(size_t y = 0; y < dims[2]; ++y)
        {
            std::stringstream jstrm; jstrm << istrm.str() << "," << y;
            for(size_t z = 0; z < dims[3]; ++z)
            {
                std::stringstream kstrm; kstrm << jstrm.str() << "," << z;
                CHECK_EQUAL(kstrm.str(), std::string(data.GetErrorMessage(SITE_1, x, y, z)));
            }
        }
    }
}


TEST(Arrays)
{
    UTL::ShmooData data;
    boost::array<unsigned,4> dims = {{1,1,1,1}};
    typedef std::pair<std::string,UTL::ShmooData::VALUE_TYPE> pair_type;
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results = boost::assign::list_of
        (pair_type("TMResultM1D Results", UTL::ShmooData::VALUE_TMResultM1D))
        (pair_type("IntM Results", UTL::ShmooData::VALUE_IntM))
        (pair_type("IntM1D Results", UTL::ShmooData::VALUE_IntM1D))
        (pair_type("UnsignedM Results", UTL::ShmooData::VALUE_UnsignedM))
        (pair_type("UnsignedM1D Results", UTL::ShmooData::VALUE_UnsignedM1D))
        (pair_type("FloatM Results", UTL::ShmooData::VALUE_FloatM))
        (pair_type("FloatM1D Results", UTL::ShmooData::VALUE_FloatM1D));
    ShmooDataTestSetup(data, dims, 1, results);
    
    CHECK_EQUAL(UTL::ActiveSites, data.GetSitesList());

    data.SetAxisCoordinate(0, 0);

    REQUIRE_EXCEPTION(data.GetIntValue(0, SITE_1, 0));
    REQUIRE_EXCEPTION(data.GetUnsignedValue(0, SITE_1, 0));
    REQUIRE_EXCEPTION(data.GetFloatValue(0, SITE_1, 0));
    {
        const int * start, * stop;
        REQUIRE_EXCEPTION(data.GetIntArrayValue(start, stop, 0, SITE_1, 0));
    }
    {
        const unsigned * start, * stop;
        REQUIRE_EXCEPTION(data.GetUnsignedArrayValue(start, stop, 0, SITE_1, 0));
    }
    {
        const double * start, * stop;
        REQUIRE_EXCEPTION(data.GetFloatArrayValue(start, stop, 0, SITE_1, 0));
    }
    {
        const TM_RESULT * start, * stop;
        REQUIRE_EXCEPTION(data.GetTestResultArrayValue(start, stop, 0, SITE_1, 0));
    }

    // TMResultM
    {
        TMResultM val;
        val[SITE_1] = TM_PASS;
        val[SITE_2] = TM_FAIL;
        val[SITE_3] = TM_NOTEST;
        val[SITE_4] = TM_PARAM_FAIL;
        val[SITE_5] = TM_REPAIRABLE;

        data.SetValue(0, val);
        for (UTL::SiteIter si1 = UTL::LoadedSites.Begin(); !si1.End(); ++si1)
        {
            UTL::SITE site = *si1;
            CHECK_EQUAL(val[site], data.GetTestResultValue(0, site, 0));
        }
    }

    // TMResultM1D
    {
        TMResultM1D val(1);
        val[SITE_1] = TM_NOTEST;
        val[SITE_2] = TM_REPAIRABLE;
        val[SITE_3] = TM_TIMEOUT;
        val[SITE_4] = TM_PARAM_FAIL;
        val[SITE_5] = TM_FAIL;

        data.SetValue(1, val);
        const TM_RESULT * start = NULL, * stop = NULL;
        for (UTL::SiteIter si1 = UTL::LoadedSites.Begin(); !si1.End(); ++si1)
        {
            UTL::SITE site = *si1;
            data.GetTestResultArrayValue(start, stop, 1, site, 0);
            CHECK(val[site] == start[0]);
            CHECK_EQUAL(1, stop - start);
        }
    }

    // IntM
    {
        IntM val;
        val[SITE_1] = 0;
        val[SITE_2] = 1;
        val[SITE_3] = 2;
        val[SITE_4] = 3;
        val[SITE_5] = 4;

        data.SetValue(2, val);
        for (UTL::SiteIter si1 = UTL::LoadedSites.Begin(); !si1.End(); ++si1)
        {
            UTL::SITE site = *si1;
            CHECK_EQUAL(val[site], data.GetIntValue(2, site, 0));
        }
    }

    // IntM1D
    {
        IntM1D val(1);
        val[SITE_1] = 0;
        val[SITE_2] = 1;
        val[SITE_3] = 2;
        val[SITE_4] = 3;
        val[SITE_5] = 4;

        data.SetValue(3, val);
        const int * start = NULL, * stop = NULL;
        for (UTL::SiteIter si1 = UTL::LoadedSites.Begin(); !si1.End(); ++si1)
        {
            UTL::SITE site = *si1;
            data.GetIntArrayValue(start, stop, 3, site, 0);
            CHECK_EQUAL(val[site], start[0]);
            CHECK_EQUAL(1, stop - start);
        }
    }

    // UnsignedM
    {
        UnsignedM val;
        val[SITE_1] = 0;
        val[SITE_2] = 1;
        val[SITE_3] = 2;
        val[SITE_4] = 3;
        val[SITE_5] = 4;

        data.SetValue(4, val);
        for (UTL::SiteIter si1 = UTL::LoadedSites.Begin(); !si1.End(); ++si1)
        {
            UTL::SITE site = *si1;
            CHECK_EQUAL(val[site], data.GetUnsignedValue(4, site, 0));
        }
    }

    // UnsignedM1D
    {
        UnsignedM1D val(1);
        val[SITE_1] = 0;
        val[SITE_2] = 1;
        val[SITE_3] = 2;
        val[SITE_4] = 3;
        val[SITE_5] = 4;

        data.SetValue(5, val);
        const unsigned * start = NULL, * stop = NULL;
        for (UTL::SiteIter si1 = UTL::LoadedSites.Begin(); !si1.End(); ++si1)
        {
            UTL::SITE site = *si1;
            data.GetUnsignedArrayValue(start, stop, 5, site, 0);
            CHECK_EQUAL(val[site], start[0]);
            CHECK_EQUAL(1, stop - start);
        }
    }

    // FloatM
    {
        FloatM val;
        val[SITE_1] = 0;
        val[SITE_2] = 1;
        val[SITE_3] = 2;
        val[SITE_4] = 3;
        val[SITE_5] = 4;

        data.SetValue(6, val);
        for (UTL::SiteIter si1 = UTL::LoadedSites.Begin(); !si1.End(); ++si1)
        {
            UTL::SITE site = *si1;
            CHECK_EQUAL(val[site], data.GetFloatValue(6, site, 0));
        }
    }

    // FloatM1D
    {
        FloatM1D val(1);
        val[SITE_1] = 0;
        val[SITE_2] = 1;
        val[SITE_3] = 2;
        val[SITE_4] = 3;
        val[SITE_5] = 4;

        data.SetValue(7, val);
        const double * start = NULL, * stop = NULL;
        for (UTL::SiteIter si1 = UTL::LoadedSites.Begin(); !si1.End(); ++si1)
        {
            UTL::SITE site = *si1;
            data.GetFloatArrayValue(start, stop, 7, site, 0);
            CHECK_EQUAL(val[site], start[0]);
            CHECK_EQUAL(1, stop - start);
        }
    }
}

TEST(Transitions)
{
    UTL::ShmooData data;
    boost::array<unsigned,4> dims = {{1,6,4,2}};
    typedef std::pair<std::string,UTL::ShmooData::VALUE_TYPE> pair_type;
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results = boost::assign::list_of
        (pair_type("UnsignedM1D Results", UTL::ShmooData::VALUE_UnsignedM1D));
    ShmooDataTestSetup(data, dims, 3, results);
    
    CHECK_EQUAL(UTL::ActiveSites, data.GetSitesList());

    REQUIRE_EXCEPTION(data.GetTransitionCoordinate(0, SITE_1, 0));

    for (UTL::SiteIter si1 = UTL::LoadedSites.Begin(); !si1.End(); ++si1)
    {
        unsigned usite = reinterpret_cast<const unsigned&>(*si1);
        for(size_t y = 0; y < dims[2]; ++y)
        {
            for(size_t z = 0; z < dims[3]; ++z)
            {
                data.AddTransition(*si1, usite%2 + 1 + z, y, z);
                data.AddTransition(*si1, usite%2 + 2 + z, y, z);
            }
        }
    }
    REQUIRE_EXCEPTION(data.GetTransitionCoordinate(2, SITE_1, 0));

    for(size_t y = 0; y < dims[2]; ++y)
    {
        for(size_t z = 0; z < dims[3]; ++z)
        {
            for (UTL::SiteIter si1 = UTL::LoadedSites.Begin(); !si1.End(); ++si1)
            {
                unsigned count = data.GetNumberOfTransitions(*si1, y, z);
                CHECK_EQUAL(2, count);

                unsigned usite = reinterpret_cast<const unsigned&>(*si1);
                for(unsigned it = 0; it < count; ++it)
                {
                    unsigned transition = data.GetTransitionCoordinate(it, *si1, y, z);
                    CHECK_EQUAL(usite%2 + (it+1) + z, transition);
                }
            }
        }
    }
}


TEST(AllValues)
{
    UTL::ShmooData data;
    #ifdef DEBUG
    boost::array<unsigned,4> dims = {{5,10,15,20}};
    #else
    boost::array<unsigned,4> dims = {{2,20,30,40}};
    #endif

    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    std::cout << "Setup" << std::endl;
    {
        boost::timer::auto_cpu_timer t;
        ShmooDataTestSetup(data, dims, 3, results);
    }

    REQUIRE_EXCEPTION(data.SetValue(0,IntS(0)));
    REQUIRE_EXCEPTION(data.SetValue(1,IntS(0)));
    REQUIRE_EXCEPTION(data.SetPinIndex(dims[0]+1));
    REQUIRE_EXCEPTION(data.SetAxisCoordinate(0,dims[1]+1));
    REQUIRE_EXCEPTION(data.SetAxisCoordinate(1,dims[2]+1));
    REQUIRE_EXCEPTION(data.SetAxisCoordinate(2,dims[3]+1));
    REQUIRE_EXCEPTION(data.SetAxisCoordinate(3,0));

    TMResultM tmVals[] = { TMResultM(TM_PASS), TMResultM(TM_FAIL), TMResultM(TM_NOTEST), TMResultM(TM_PARAM_FAIL), TMResultM(TM_REPAIRABLE), TMResultM(TM_TIMEOUT) };
    TM_RESULT tmPrimVals[] = { TM_PASS, TM_FAIL, TM_NOTEST, TM_PARAM_FAIL, TM_REPAIRABLE, TM_TIMEOUT };

    const static unsigned tmValsSize = sizeof(tmVals) / sizeof(TMResultM);

    std::cout << "SetVaue, " << (dims[0]*dims[1]*dims[2]*dims[3]) << " times" << std::endl;
    {
        boost::timer::auto_cpu_timer t;
        for(int p = -1; p <= data.GetMaxPinIndex(); ++p)
        {
            data.SetPinIndex(p);
            for(unsigned x = 0; x <= data.GetMaxAxisCoordinate(0); ++x)
            {
                data.SetAxisCoordinate(0,x);
                for(unsigned y = 0; y <= data.GetMaxAxisCoordinate(1); ++y)
                {
                    data.SetAxisCoordinate(1,y);
                    for(unsigned z = 0; z <= data.GetMaxAxisCoordinate(2); ++z)
                    {
                        data.SetAxisCoordinate(2,z);
                        data.SetValue(0, tmVals[(p+x+y+z) % tmValsSize]);
                    }
                }
            }
        }
    }

    std::cout << "GetValue, " << (dims[0]*dims[1]*dims[2]*dims[3]) << " times" << std::endl;
    {
        boost::timer::auto_cpu_timer t;
        for(int p = -1; p <= data.GetMaxPinIndex(); ++p)
        {
            for(unsigned x = 0; x <= data.GetMaxAxisCoordinate(0); ++x)
            {
                for(unsigned y = 0; y <= data.GetMaxAxisCoordinate(1); ++y)
                {
                    for(unsigned z = 0; z <= data.GetMaxAxisCoordinate(2); ++z)
                    {
                        CHECK_EQUAL(tmVals[(p+x+y+z) % tmValsSize], data.GetValue(0, x, y, z, p));
                    }
                }
            }
        }
    }

    std::cout << "GetTestResultValue, " << (UTL::LoadedSites.GetNumSites()*dims[0]*dims[1]*dims[2]*dims[3]) << " times" << std::endl;
    {
        boost::timer::auto_cpu_timer t;
        for (UTL::SiteIter si1 = UTL::LoadedSites.Begin(); !si1.End(); ++si1)
        {
            UTL::SITE site = *si1;
            for(unsigned p = -1; p <= data.GetMaxPinIndex(); ++p)
            {
                for(unsigned x = 0; x <= data.GetMaxAxisCoordinate(0); ++x)
                {
                    for(unsigned y = 0; y <= data.GetMaxAxisCoordinate(1); ++y)
                    {
                        for(unsigned z = 0; z < data.GetMaxAxisCoordinate(2); ++z)
                        {
                            CHECK_EQUAL(tmPrimVals[(p+x+y+z) % tmValsSize], data.GetTestResultValue(0, site, x, y, z, p));
                        }
                    }
                }
            }
        }
    }

    data.GetTestResultValue(0, SITE_1, 
        data.GetMaxAxisCoordinate(0),
        data.GetMaxAxisCoordinate(1),
        data.GetMaxAxisCoordinate(2),
        data.GetMaxPinIndex());
    REQUIRE_EXCEPTION(data.GetTestResultValue(0, SITE_1, 
        data.GetMaxAxisCoordinate(0)+1,
        data.GetMaxAxisCoordinate(1),
        data.GetMaxAxisCoordinate(2),
        data.GetMaxPinIndex()));
    REQUIRE_EXCEPTION(data.GetTestResultValue(0, SITE_1, 
        data.GetMaxAxisCoordinate(0),
        data.GetMaxAxisCoordinate(1)+1,
        data.GetMaxAxisCoordinate(2),
        data.GetMaxPinIndex()));
    REQUIRE_EXCEPTION(data.GetTestResultValue(0, SITE_1, 
        data.GetMaxAxisCoordinate(0),
        data.GetMaxAxisCoordinate(1),
        data.GetMaxAxisCoordinate(2)+1,
        data.GetMaxPinIndex()));
    REQUIRE_EXCEPTION(data.GetTestResultValue(0, SITE_1, 
        data.GetMaxAxisCoordinate(0),
        data.GetMaxAxisCoordinate(1),
        data.GetMaxAxisCoordinate(2),
        data.GetMaxPinIndex()+1));
}

TEST(Errors)
{
    boost::array<unsigned,4> dims = {{2,1,1,1}};
    typedef std::pair<std::string,UTL::ShmooData::VALUE_TYPE> pair_type;
    {
        UTL::ShmooData data;
        std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results = boost::assign::list_of
            (pair_type("Invalid Results", (UTL::ShmooData::VALUE_TYPE)(-1))); // Test for an invalid VALUE_TYPE.
        REQUIRE_EXCEPTION(ShmooDataTestSetup(data, dims, 3, results));
    }
    
    {
        std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
        UTL::ShmooData data;
        REQUIRE_EXCEPTION(ShmooDataTestSetup(data, dims, 4, results)); // <= 3 axis
    }
    
    {
        std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
        UTL::ShmooData data;
        ShmooDataTestSetup(data, dims, 3, results);
        REQUIRE_EXCEPTION(ShmooDataTestSetup(data, dims, 3, results)); // call resize twice
    }
    {
        std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
        UTL::ShmooData data;
        ShmooDataTestSetup(data, dims, 3, results);
        REQUIRE_EXCEPTION(data.GetResultType(1));
        REQUIRE_EXCEPTION(data.GetResultName(1));
        CHECK_EQUAL("", data.GetResultUnits(1));

        REQUIRE_EXCEPTION(data.SetAxisCoordinate(0,1));
        REQUIRE_EXCEPTION(data.SetAxisCoordinate(1,1));
        REQUIRE_EXCEPTION(data.SetAxisCoordinate(2,1));

        REQUIRE_EXCEPTION(data.AddTransition(SITE_1, 1, 1, 1, 1));
        REQUIRE_EXCEPTION(data.IsValueValid(0, 1, 1, 1, 1));
        REQUIRE_EXCEPTION(data.IsValueValid(0, SITE_1, 1, 1, 1, 1));
    }
}

TEST(Sites)
{

    UTL::RunTime.SetActiveSites(SITE_1);
    CHECK_EQUAL(UTL::ActiveSites, UTL::Sites(SITE_1));

    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    UTL::ShmooData data;
    boost::array<unsigned,4> dims = {{2,1,1,1}};
    ShmooDataTestSetup(data, dims, 3, results);

    CHECK_EQUAL(UTL::ActiveSites, data.GetSitesList());
}

LOAD_OBJECTS_RUN_ALL("sites.uno");
