#include <Unison.h>

#include "UTL_ShmooAlgorithm.h"
#include "UTL_ShmooFormatter.h"
#include "unit_test/BoostTestSut.h"

class TestAlgorithm : public ShmooAlgorithm
{

public:
    TestAlgorithm (StringS const & name): ShmooAlgorithm(name)
    {}

    unsigned GetNumberOfSupportedAxes() const {return 0;}

    void Setup (const Shmoo& shmoo, ShmooData& shmoo_data)  {}

    void Begin () {}

    void Next () {}

    UnsignedM GetCoordinate (unsigned axis_index) const { return 0; }

    BoolM End () const { return true; }
};

class TestFormatter : public ShmooFormatter
{
public:
    TestFormatter (StringS const & name) : ShmooFormatter(name)
    {}
    void Execute (const Shmoo& shmoo) {}
};

// this overrides the built-in and tests ManagerData::remove
// when algorithms are destructed not in the order of creation
class SearchAlgorithm : public ShmooAlgorithm
{
public:
    SearchAlgorithm() : ShmooAlgorithm("LINEAR_SEARCH") {}
    ~SearchAlgorithm() {}
    unsigned  GetNumberOfSupportedAxes() const { return 0; }
    UnsignedM GetCoordinate(unsigned) const    { return 0; }
    void      Setup(const Shmoo &, ShmooData &) {}
    void      Begin() {}
    void      Next() {}
    BoolM     End() const { return true; }
} linear;

// save before adding GlobalAlgorithm & GlobalFormatter
int numAlgorithms = ShmooAlgorithmManager::GetAlgorithms().size();
int numFormatters = ShmooFormatterManager::GetFormatters().size();

TestAlgorithm globalAlgorithm("GlobalAlgorithm");
TestFormatter globalFormatter("GlobalFormatter");

BOOST_AUTO_TEST_SUITE(ShmooAlgorithm)

BOOST_AUTO_TEST_CASE(GlobalTest1)
{
    BOOST_REQUIRE_EQUAL("GlobalAlgorithm", globalAlgorithm.GetName());
    BOOST_REQUIRE(globalAlgorithm.GetName().Valid());
    BOOST_REQUIRE(globalAlgorithm.GetName().Length());
    UTL::ShmooAlgorithm * ptr1 = ShmooAlgorithmManager::GetAlgorithm("GlobalAlgorithm");
    BOOST_REQUIRE(ptr1);
    BOOST_REQUIRE_EQUAL("GlobalAlgorithm", ptr1->GetName());

    UTL::ShmooAlgorithm * ptr2 = &globalAlgorithm;
    BOOST_REQUIRE_EQUAL(ptr1,ptr2);
    BOOST_REQUIRE_EQUAL(1 + numAlgorithms, ShmooAlgorithmManager::GetAlgorithms().size());
    BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooAlgorithm*>(&globalAlgorithm), ShmooAlgorithmManager::GetAlgorithms()[0 + numAlgorithms]);
}
BOOST_AUTO_TEST_CASE(GlobalTest2)
{
    {
        TestAlgorithm algorithm("Algorithm");
        BOOST_REQUIRE_EQUAL("Algorithm", algorithm.GetName());
        BOOST_REQUIRE(algorithm.GetName().Valid());
        BOOST_REQUIRE(algorithm.GetName().Length());
        UTL::ShmooAlgorithm * ptr1 = ShmooAlgorithmManager::GetAlgorithm("Algorithm");
        BOOST_REQUIRE(ptr1);
        BOOST_REQUIRE_EQUAL("Algorithm", ptr1->GetName());

        UTL::ShmooAlgorithm * ptr2 = &algorithm;
        BOOST_REQUIRE_EQUAL(ptr1,ptr2);
        BOOST_REQUIRE_EQUAL(2 + numAlgorithms, ShmooAlgorithmManager::GetAlgorithms().size());
        BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooAlgorithm*>(&globalAlgorithm), ShmooAlgorithmManager::GetAlgorithms()[0 + numAlgorithms]);
        BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooAlgorithm*>(&algorithm), ShmooAlgorithmManager::GetAlgorithms()[1 + numAlgorithms]);
    }
    BOOST_REQUIRE_EQUAL((UTL::ShmooAlgorithm*)NULL, ShmooAlgorithmManager::GetAlgorithm("Algorithm"));
    BOOST_REQUIRE_EQUAL(1 + numAlgorithms, ShmooAlgorithmManager::GetAlgorithms().size());
    BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooAlgorithm*>(&globalAlgorithm), ShmooAlgorithmManager::GetAlgorithms()[0 + numAlgorithms]);
    {
        TestAlgorithm algorithm("Algorithm");
        BOOST_REQUIRE_EQUAL("Algorithm", algorithm.GetName());
        BOOST_REQUIRE(algorithm.GetName().Valid());
        BOOST_REQUIRE(algorithm.GetName().Length());
        UTL::ShmooAlgorithm * ptr1 = ShmooAlgorithmManager::GetAlgorithm("Algorithm");
        BOOST_REQUIRE(ptr1);
        BOOST_REQUIRE_EQUAL("Algorithm", ptr1->GetName());

        UTL::ShmooAlgorithm * ptr2 = &algorithm;
        BOOST_REQUIRE_EQUAL(ptr1,ptr2);
        BOOST_REQUIRE_EQUAL(2 + numAlgorithms, ShmooAlgorithmManager::GetAlgorithms().size());
        BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooAlgorithm*>(&globalAlgorithm), ShmooAlgorithmManager::GetAlgorithms()[0 + numAlgorithms]);
        BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooAlgorithm*>(&algorithm), ShmooAlgorithmManager::GetAlgorithms()[1 + numAlgorithms]);

        {
            TestAlgorithm algorithm("Algorithm");
            BOOST_REQUIRE_EQUAL("Algorithm", algorithm.GetName());
            BOOST_REQUIRE(algorithm.GetName().Valid());
            BOOST_REQUIRE(algorithm.GetName().Length());
            UTL::ShmooAlgorithm * ptr1 = ShmooAlgorithmManager::GetAlgorithm("Algorithm");
            BOOST_REQUIRE(ptr1);
            BOOST_REQUIRE_EQUAL("Algorithm", ptr1->GetName());

            UTL::ShmooAlgorithm * ptr2 = &algorithm;
            BOOST_REQUIRE_EQUAL(ptr1,ptr2);
            BOOST_REQUIRE_EQUAL(2 + numAlgorithms, ShmooAlgorithmManager::GetAlgorithms().size());
            BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooAlgorithm*>(&globalAlgorithm), ShmooAlgorithmManager::GetAlgorithms()[0 + numAlgorithms]);
            BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooAlgorithm*>(&algorithm), ShmooAlgorithmManager::GetAlgorithms()[1 + numAlgorithms]);
        }
        BOOST_REQUIRE_EQUAL((UTL::ShmooAlgorithm*)NULL, ShmooAlgorithmManager::GetAlgorithm("Algorithm"));
        BOOST_REQUIRE_EQUAL(1 + numAlgorithms, ShmooAlgorithmManager::GetAlgorithms().size());
        BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooAlgorithm*>(&globalAlgorithm), ShmooAlgorithmManager::GetAlgorithms()[0 + numAlgorithms]);
    }
    BOOST_REQUIRE_EQUAL((UTL::ShmooAlgorithm*)NULL, ShmooAlgorithmManager::GetAlgorithm("Algorithm"));
    BOOST_REQUIRE_EQUAL(1 + numAlgorithms, ShmooAlgorithmManager::GetAlgorithms().size());
    BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooAlgorithm*>(&globalAlgorithm), ShmooAlgorithmManager::GetAlgorithms()[0 + numAlgorithms]);
}
BOOST_AUTO_TEST_CASE(Override)
{
    BOOST_REQUIRE_EQUAL(&linear, ShmooAlgorithmManager::GetAlgorithm("LINEAR_SEARCH"));
    BOOST_REQUIRE_EQUAL(0, linear.GetMaxSearchTransition());
    linear.Cleanup();
}

BOOST_AUTO_TEST_SUITE_END()


BOOST_AUTO_TEST_SUITE(ShmooFormatter)

BOOST_AUTO_TEST_CASE(GlobalTest1)
{
    BOOST_REQUIRE_EQUAL("GlobalFormatter", globalFormatter.GetName());
    BOOST_REQUIRE(globalFormatter.GetName().Valid());
    BOOST_REQUIRE(globalFormatter.GetName().Length());
    UTL::ShmooFormatter * ptr1 = ShmooFormatterManager::GetFormatter("GlobalFormatter");
    BOOST_REQUIRE(ptr1);
    BOOST_REQUIRE_EQUAL("GlobalFormatter", ptr1->GetName());

    UTL::ShmooFormatter * ptr2 = &globalFormatter;
    BOOST_REQUIRE_EQUAL(ptr1,ptr2);
    BOOST_REQUIRE_EQUAL(1 + numFormatters, ShmooFormatterManager::GetFormatters().size());
    BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooFormatter*>(&globalFormatter), ShmooFormatterManager::GetFormatters()[0 + numFormatters]);
}
BOOST_AUTO_TEST_CASE(GlobalTest2)
{
    {
        TestFormatter algorithm("Formatter");
        BOOST_REQUIRE_EQUAL("Formatter", algorithm.GetName());
        BOOST_REQUIRE(algorithm.GetName().Valid());
        BOOST_REQUIRE(algorithm.GetName().Length());
        UTL::ShmooFormatter * ptr1 = ShmooFormatterManager::GetFormatter("Formatter");
        BOOST_REQUIRE(ptr1);
        BOOST_REQUIRE_EQUAL("Formatter", ptr1->GetName());

        UTL::ShmooFormatter * ptr2 = &algorithm;
        BOOST_REQUIRE_EQUAL(ptr1,ptr2);
        BOOST_REQUIRE_EQUAL(2 + numFormatters, ShmooFormatterManager::GetFormatters().size());
        BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooFormatter*>(&globalFormatter), ShmooFormatterManager::GetFormatters()[0 + numFormatters]);
        BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooFormatter*>(&algorithm), ShmooFormatterManager::GetFormatters()[1 + numFormatters]);
    }
    BOOST_REQUIRE_EQUAL((UTL::ShmooFormatter*)NULL, ShmooFormatterManager::GetFormatter("Formatter"));
    BOOST_REQUIRE_EQUAL(1 + numFormatters, ShmooFormatterManager::GetFormatters().size());
    BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooFormatter*>(&globalFormatter), ShmooFormatterManager::GetFormatters()[0 + numFormatters]);
    {
        TestFormatter algorithm("Formatter");
        BOOST_REQUIRE_EQUAL("Formatter", algorithm.GetName());
        BOOST_REQUIRE(algorithm.GetName().Valid());
        BOOST_REQUIRE(algorithm.GetName().Length());
        UTL::ShmooFormatter * ptr1 = ShmooFormatterManager::GetFormatter("Formatter");
        BOOST_REQUIRE(ptr1);
        BOOST_REQUIRE_EQUAL("Formatter", ptr1->GetName());

        UTL::ShmooFormatter * ptr2 = &algorithm;
        BOOST_REQUIRE_EQUAL(ptr1,ptr2);
        BOOST_REQUIRE_EQUAL(2 + numFormatters, ShmooFormatterManager::GetFormatters().size());
        BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooFormatter*>(&globalFormatter), ShmooFormatterManager::GetFormatters()[0 + numFormatters]);
        BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooFormatter*>(&algorithm), ShmooFormatterManager::GetFormatters()[1 + numFormatters]);

        {
            TestFormatter algorithm("Formatter");
            BOOST_REQUIRE_EQUAL("Formatter", algorithm.GetName());
            BOOST_REQUIRE(algorithm.GetName().Valid());
            BOOST_REQUIRE(algorithm.GetName().Length());
            UTL::ShmooFormatter * ptr1 = ShmooFormatterManager::GetFormatter("Formatter");
            BOOST_REQUIRE(ptr1);
            BOOST_REQUIRE_EQUAL("Formatter", ptr1->GetName());

            UTL::ShmooFormatter * ptr2 = &algorithm;
            BOOST_REQUIRE_EQUAL(ptr1,ptr2);
            BOOST_REQUIRE_EQUAL(2 + numFormatters, ShmooFormatterManager::GetFormatters().size());
            BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooFormatter*>(&globalFormatter), ShmooFormatterManager::GetFormatters()[0 + numFormatters]);
            BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooFormatter*>(&algorithm), ShmooFormatterManager::GetFormatters()[1 + numFormatters]);
        }
        BOOST_REQUIRE_EQUAL((UTL::ShmooFormatter*)NULL, ShmooFormatterManager::GetFormatter("Formatter"));
        BOOST_REQUIRE_EQUAL(1 + numFormatters, ShmooFormatterManager::GetFormatters().size());
        BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooFormatter*>(&globalFormatter), ShmooFormatterManager::GetFormatters()[0 + numFormatters]);
    }
    BOOST_REQUIRE_EQUAL((UTL::ShmooFormatter*)NULL, ShmooFormatterManager::GetFormatter("Formatter"));
    BOOST_REQUIRE_EQUAL(1 + numFormatters, ShmooFormatterManager::GetFormatters().size());
    BOOST_REQUIRE_EQUAL(static_cast<UTL::ShmooFormatter*>(&globalFormatter), ShmooFormatterManager::GetFormatters()[0 + numFormatters]);
}

BOOST_AUTO_TEST_SUITE_END()

RUN_TESTS();
