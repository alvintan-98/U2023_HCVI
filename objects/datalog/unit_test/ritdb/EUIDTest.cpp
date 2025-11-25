#define BOOST_TEST_MODULE EUIDTest

#include <boost/test/included/unit_test.hpp>
#include "RITdbWriters.h"

#include "cosmos/cosmlib/time/CpuTickTime.h"
#include "cosmos/cosmlib/numeric/EngValue.h"

BOOST_AUTO_TEST_SUITE(EUID)

BOOST_AUTO_TEST_CASE(Lookup)
{
    using namespace UTL;
    using namespace LTXC;
    {
        RITDatabaseWriter writer { "", true };
        BOOST_REQUIRE(writer.Valid());

        StringS np1("PreInit");
        StringS np2("EUIDType_65");
        StringS np3("EUIDType_66");
        StringS n0("EUIDType_1");
        StringS n4("Xyzabdcoouenouwouhewouh");
        StringS n5("Xyzabdcouenohewouh");
        StringS n6("Xyzabenohewouh");
        StringS n7("XyzabenohewouhXyzabenohewouhXyzabenohewouhXyzabenohewouhXyzabenohewouhXyzabenohewouhXyzabenohewouhXyzabenohewouh");
        RITWriterBase::EntityID pb1, pb2, pb3;
        {
            pb1 = writer.GetEntityID(np1); // Pre-init, do no measure time.
        }

        Cosmos::CpuTickTime t0(0), r0(0);
        Cosmos::CpuTickTime t1(0), r1(0);
        Cosmos::CpuTickTime t2(0), r2(0);
        Cosmos::CpuTickTime t3(0), r3(0);
        Cosmos::CpuTickTime t4(0), r4(0);
        Cosmos::CpuTickTime t5(0), r5(0);
        Cosmos::CpuTickTime t6(0), r6(0);
        Cosmos::CpuTickTime t7(0), r7(0);
        Cosmos::CpuTickTime t8(0), r8(0);
        Cosmos::CpuTickTime t9(0), r9(0);
        Cosmos::CpuTickTime ta(0), ra(0);
        RITWriterBase::EntityID euidTestTbl1[10];
        RITWriterBase::EntityID euidTestTbl2[10];

        pb2 = writer.GetEntityID(np2);
        t0.tag();
        euidTestTbl1[0] = writer.GetEntityID(n0, 1000);
        t1.tag();
        euidTestTbl1[1] = writer.GetEntityID(n0, 1001);
        t2.tag();
        euidTestTbl1[2] = writer.GetEntityID(n0, 1002);
        t3.tag();
        euidTestTbl1[3] = writer.GetEntityID(n0, 1003);
        t4.tag();
        euidTestTbl1[4] = writer.GetEntityID(n4);
        t5.tag();
        euidTestTbl1[5] = writer.GetEntityID(n5);
        t6.tag();
        euidTestTbl1[6] = writer.GetEntityID(n6);
        t7.tag();
        euidTestTbl1[7] = writer.GetEntityID(n7);
        t8.tag();
        euidTestTbl1[8] = writer.GetEntityID(n7, 100);
        t9.tag();
        euidTestTbl1[9] = writer.GetEntityID(n7, 102);
        ta.tag();
    
     // Look at reload times
        pb3 = writer.GetEntityID(np3);
        r0.tag();
        euidTestTbl2[0] = writer.GetEntityID(n0, 1000);
        r1.tag();
        euidTestTbl2[1] = writer.GetEntityID(n0, 1001);
        r2.tag();
        euidTestTbl2[2] = writer.GetEntityID(n0, 1002);
        r3.tag();
        euidTestTbl2[3] = writer.GetEntityID(n0, 1003);
        r4.tag();
        euidTestTbl2[4] = writer.GetEntityID(n4);
        r5.tag();
        euidTestTbl2[5] = writer.GetEntityID(n5);
        r6.tag();
        euidTestTbl2[6] = writer.GetEntityID(n6);
        r7.tag();
        euidTestTbl2[7] = writer.GetEntityID(n7);
        r8.tag();
        euidTestTbl2[8] = writer.GetEntityID(n7, 100);
        r9.tag();
        euidTestTbl2[9] = writer.GetEntityID(n7, 102);
        ra.tag();
    
        Cosmos::CpuTickTime ut0(0);
        Cosmos::CpuTickTime ut1(0);
        Cosmos::CpuTickTime ut2(0);
        Cosmos::CpuTickTime ut3(0);
        Cosmos::CpuTickTime ut4(0);
        ut0.tag();
        std::string sval1(writer.GetUuid());
        ut1.tag();
        std::string sval2(writer.GetUuid());
        ut2.tag();
        std::string sval3(writer.GetUuid());
        ut3.tag();
        std::string sval4(writer.GetUuid());
        ut4.tag();

        std::cout<<" EUID[0]="<<euidTestTbl1[0]<<" time:"<<Cosmos::SecondsValue(t1.time(t0))<<" reuse:"<<Cosmos::SecondsValue(r1.time(r0))<<std::endl;
        std::cout<<" EUID[1]="<<euidTestTbl1[1]<<" time:"<<Cosmos::SecondsValue(t2.time(t1))<<" reuse:"<<Cosmos::SecondsValue(r2.time(r1))<<std::endl;
        std::cout<<" EUID[2]="<<euidTestTbl1[2]<<" time:"<<Cosmos::SecondsValue(t3.time(t2))<<" reuse:"<<Cosmos::SecondsValue(r3.time(r2))<<std::endl;
        std::cout<<" EUID[3]="<<euidTestTbl1[3]<<" time:"<<Cosmos::SecondsValue(t4.time(t3))<<" reuse:"<<Cosmos::SecondsValue(r4.time(r3))<<std::endl;
        std::cout<<" EUID[4]="<<euidTestTbl1[4]<<" time:"<<Cosmos::SecondsValue(t5.time(t4))<<" reuse:"<<Cosmos::SecondsValue(r5.time(r4))<<std::endl;
        std::cout<<" EUID[5]="<<euidTestTbl1[5]<<" time:"<<Cosmos::SecondsValue(t6.time(t5))<<" reuse:"<<Cosmos::SecondsValue(r6.time(r5))<<std::endl;
        std::cout<<" EUID[6]="<<euidTestTbl1[6]<<" time:"<<Cosmos::SecondsValue(t7.time(t6))<<" reuse:"<<Cosmos::SecondsValue(r7.time(r6))<<std::endl;
        std::cout<<" EUID[7]="<<euidTestTbl1[7]<<" time:"<<Cosmos::SecondsValue(t8.time(t7))<<" reuse:"<<Cosmos::SecondsValue(r8.time(r7))<<std::endl;
        std::cout<<" EUID[8]="<<euidTestTbl1[8]<<" time:"<<Cosmos::SecondsValue(t9.time(t8))<<" reuse:"<<Cosmos::SecondsValue(r9.time(r8))<<std::endl;
        std::cout<<" EUID[9]="<<euidTestTbl1[9]<<" time:"<<Cosmos::SecondsValue(ta.time(t9))<<" reuse:"<<Cosmos::SecondsValue(ra.time(r9))<<std::endl;

        BOOST_REQUIRE_NE(euidTestTbl1[0], euidTestTbl1[1]);
        BOOST_REQUIRE_NE(euidTestTbl1[1], euidTestTbl1[2]);
        BOOST_REQUIRE_NE(euidTestTbl1[2], euidTestTbl1[3]);
        BOOST_REQUIRE_NE(euidTestTbl1[3], euidTestTbl1[4]);
        BOOST_REQUIRE_NE(euidTestTbl1[4], euidTestTbl1[5]);
        BOOST_REQUIRE_NE(euidTestTbl1[5], euidTestTbl1[6]);
        BOOST_REQUIRE_NE(euidTestTbl1[6], euidTestTbl1[7]);
        BOOST_REQUIRE_NE(euidTestTbl1[7], euidTestTbl1[8]);
        BOOST_REQUIRE_NE(euidTestTbl1[8], euidTestTbl1[9]);
        BOOST_REQUIRE(pb1.IsNew());
        BOOST_REQUIRE(pb2.IsNew());
        BOOST_REQUIRE(pb3.IsNew());
        BOOST_REQUIRE(euidTestTbl1[0].IsNew());
        BOOST_REQUIRE(euidTestTbl1[1].IsNew());
        BOOST_REQUIRE(euidTestTbl1[2].IsNew());
        BOOST_REQUIRE(euidTestTbl1[3].IsNew());
        BOOST_REQUIRE(euidTestTbl1[4].IsNew());
        BOOST_REQUIRE(euidTestTbl1[5].IsNew());
        BOOST_REQUIRE(euidTestTbl1[6].IsNew());
        BOOST_REQUIRE(euidTestTbl1[7].IsNew());
        BOOST_REQUIRE(euidTestTbl1[8].IsNew());
        BOOST_REQUIRE(euidTestTbl1[9].IsNew());
        BOOST_REQUIRE(!euidTestTbl2[0].IsNew());
        BOOST_REQUIRE(!euidTestTbl2[1].IsNew());
        BOOST_REQUIRE(!euidTestTbl2[2].IsNew());
        BOOST_REQUIRE(!euidTestTbl2[3].IsNew());
        BOOST_REQUIRE(!euidTestTbl2[4].IsNew());
        BOOST_REQUIRE(!euidTestTbl2[5].IsNew());
        BOOST_REQUIRE(!euidTestTbl2[6].IsNew());
        BOOST_REQUIRE(!euidTestTbl2[7].IsNew());
        BOOST_REQUIRE(!euidTestTbl2[8].IsNew());
        BOOST_REQUIRE(!euidTestTbl2[9].IsNew());
        BOOST_REQUIRE_EQUAL(euidTestTbl1[0], euidTestTbl2[0]);
        BOOST_REQUIRE_EQUAL(euidTestTbl1[1], euidTestTbl2[1]);
        BOOST_REQUIRE_EQUAL(euidTestTbl1[2], euidTestTbl2[2]);
        BOOST_REQUIRE_EQUAL(euidTestTbl1[3], euidTestTbl2[3]);
        BOOST_REQUIRE_EQUAL(euidTestTbl1[4], euidTestTbl2[4]);
        BOOST_REQUIRE_EQUAL(euidTestTbl1[5], euidTestTbl2[5]);
        BOOST_REQUIRE_EQUAL(euidTestTbl1[6], euidTestTbl2[6]);
        BOOST_REQUIRE_EQUAL(euidTestTbl1[7], euidTestTbl2[7]);
        BOOST_REQUIRE_EQUAL(euidTestTbl1[8], euidTestTbl2[8]);
        BOOST_REQUIRE_EQUAL(euidTestTbl1[9], euidTestTbl2[9]);

        std::cout<<" UUID[1]="<<sval1<<" time:"<<Cosmos::SecondsValue(ut1.time(ut0))<<std::endl;
        std::cout<<" UUID[2]="<<sval2<<" time:"<<Cosmos::SecondsValue(ut2.time(ut1))<<std::endl;
        std::cout<<" UUID[3]="<<sval3<<" time:"<<Cosmos::SecondsValue(ut3.time(ut2))<<std::endl;
        std::cout<<" UUID[4]="<<sval4<<" time:"<<Cosmos::SecondsValue(ut4.time(ut3))<<std::endl;

        auto newId = writer.GetEntityID(n0, 1000);
        BOOST_REQUIRE_EQUAL(euidTestTbl1[0], newId);
        BOOST_REQUIRE(!newId.IsNew());

        newId = writer.GetEntityID(n0, 1000, true);
        BOOST_REQUIRE_NE(euidTestTbl1[0], newId);
        BOOST_REQUIRE(newId.IsNew());

        BOOST_REQUIRE_EQUAL(newId, writer.GetEntityID(n0, 1000));
    }
}

BOOST_AUTO_TEST_SUITE_END()
