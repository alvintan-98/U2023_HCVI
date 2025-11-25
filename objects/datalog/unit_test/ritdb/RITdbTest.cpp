#define BOOST_TEST_MODULE RITdbTest

#include <boost/test/included/unit_test.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/type_index.hpp>
#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/date_time/c_local_time_adjustor.hpp>
#include <boost/optional.hpp>
#include <boost/optional/optional_io.hpp>

#include "stgcore/licensing/client/Licensing.h"

#include "RITdbWriters.h"
#include "RITdbInterface.h"

#include "SQLiteCpp/Database.h"
#include "SQLiteCpp/Statement.h"
#include "SQLiteCpp/Transaction.h"

#include "mqtt/client.h"
#include <tuple>

#include "tao/json/to_string.hpp"
#include "tao/json/cbor.hpp"

using namespace UTL;

typedef boost::optional<std::string> optstr_t;
typedef std::tuple<int64_t, int64_t, std::string, optstr_t, optstr_t> expected_type;
typedef std::vector<expected_type> expected_vector_type;

enum RowTupleKeys : size_t
{
    RIT_ENTITY_ID = 0,
    RIT_INDEX_ID,
    RIT_NAME,
    RIT_VALUE,
    RIT_VALUE2
};

namespace
{
    struct is_exception
    {
        std::string str;
        bool operator()(std::runtime_error const & ex) const { return ex.what() == str; }
    };

    optstr_t NullOpt;

    boost::optional<std::string> GetValue(SQLite::Column const & col)
    {
        boost::optional<std::string> ret;
        if (col.isNull())
            return ret;
        ret = col.getString();
        return ret;
    }

    template<class W>
    struct GetNewEntityID
    {
        int64_t operator()()
        {
            return writer.GetNewEntityID();
        }
        W & writer;
    };

    struct GetEntity
    {
        RITRows::Entity operator()()
        {
            return RITRows::Entity{name, ++count};
        }
        const char * name;
        int64_t count;
    };

    int64_t GetExpectedEntityId(int64_t id) { return id; }
    int64_t GetExpectedEntityId(RITRows::Entity const & ent)
    {
        return ent.GetTestNumber();
    }

    void Flush(UTL::RITRows const &) {}
    void Flush(UTL::RITStreamWriter const &) {}
    void Flush(UTL::RITDatabaseWriter & writer) { writer.FlushDatabase(); }

    // These tests write out specific data to the writer and adds expected rows to the expeced vector
    template<class W, class EIDF, class E, class V>
    void PrimitiveTest(W & writer, EIDF & eidf, E & expected, V && val)
    {
        auto entityId = eidf();
        auto expEntityId = GetExpectedEntityId(entityId);

        writer.Write(entityId, 0, "Test1", val);
        writer.Write(entityId, 0, "Test2", val, "Value2");

        std::string strVal = boost::lexical_cast<std::string>(val);
        expected.emplace_back(typename E::value_type { expEntityId, 0, "Test1", strVal, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "Test2", strVal, optstr_t{"Value2"} });
    }

    template<class W, class EIDF, class E, class V>
    void PrimitiveArrTest(W & writer, EIDF & eidf, E & expected, std::vector<V> const & arr)
    {
        auto entityId = eidf();
        auto expEntityId = GetExpectedEntityId(entityId);
        auto pair = std::make_pair(arr.data(), arr.data() + arr.size());

        writer.Write(entityId, "Test1", pair);
        writer.Write(entityId, "Test2", pair, "Value2");

        size_t it = 1;
        for(auto && val : arr)
        {
            std::string strVal = boost::lexical_cast<std::string>(val);
            expected.emplace_back(typename E::value_type { expEntityId, it, "Test1", strVal, NullOpt });
            ++it;
        }
        it = 1;
        for(auto && val : arr)
        {
            std::string strVal = boost::lexical_cast<std::string>(val);
            expected.emplace_back(typename E::value_type { expEntityId, it, "Test2", strVal, optstr_t{"Value2"} });
            ++it;
        }
    }

    template<class W, class EIDF, class E>
    void IntSTest(W & writer, EIDF & eidf, E & expected)
    {
        auto entityId = eidf();
        auto expEntityId = GetExpectedEntityId(entityId);
        IntS v1 {-1};
        IntS v2 {UTL_VOID};
        writer.WriteSV(entityId, 0, "Test1", v1);
        writer.WriteSV(entityId, 0, "Test2", v2, "Value2");

        expected.emplace_back(typename E::value_type { expEntityId, 0, "Test1", optstr_t{"-1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "Test2", NullOpt, optstr_t{"Value2"} });
    }

    template<class W, class EIDF, class E>
    void UnsignedSTest(W & writer, EIDF & eidf, E & expected)
    {
        auto entityId = eidf();
        auto expEntityId = GetExpectedEntityId(entityId);
        UnsignedS v1 {1};
        UnsignedS v2 {UTL_VOID};
        writer.WriteSV(entityId, 0, "Test1", v1);
        writer.WriteSV(entityId, 0, "Test2", v2, "Value2");

        expected.emplace_back(typename E::value_type { expEntityId, 0, "Test1", optstr_t{"1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "Test2", NullOpt, optstr_t{"Value2"} });
    }

    template<class W, class EIDF, class E>
    void FloatSTest(W & writer, EIDF & eidf, E & expected)
    {
        auto entityId = eidf();
        auto expEntityId = GetExpectedEntityId(entityId);
        FloatS v1 {1.5};
        FloatS v2 {UTL_VOID};
        writer.WriteSV(entityId, 0, "Test1", v1);
        writer.WriteSV(entityId, 0, "Test2", v2, "Value2");

        expected.emplace_back(typename E::value_type { expEntityId, 0, "Test1", optstr_t{"1.5"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "Test2", NullOpt, optstr_t{"Value2"} });
    }

    template<class W, class EIDF, class E>
    void IntS1DTest(W & writer, EIDF & eidf, E & expected)
    {
        auto entityId = eidf();
        auto expEntityId = GetExpectedEntityId(entityId);
        IntS1D v1 {5, -1};
        IntS1D v2 {UTL_VOID};
        writer.WriteSV(entityId, "Test1", v1);
        writer.WriteSV(entityId, "Test2", v2, "Value2");

        expected.emplace_back(typename E::value_type { expEntityId, 1, "Test1", optstr_t{"-1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 2, "Test1", optstr_t{"-1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 3, "Test1", optstr_t{"-1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 4, "Test1", optstr_t{"-1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 5, "Test1", optstr_t{"-1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "Test2", NullOpt, optstr_t{"Value2"} });
    }

    template<class W, class EIDF, class E>
    void UnsignedS1DTest(W & writer, EIDF & eidf, E & expected)
    {
        auto entityId = eidf();
        auto expEntityId = GetExpectedEntityId(entityId);
        UnsignedS1D v1 {5, 1};
        UnsignedS1D v2 {UTL_VOID};
        writer.WriteSV(entityId, "Test1", v1);
        writer.WriteSV(entityId, "Test2", v2, "Value2");

        expected.emplace_back(typename E::value_type { expEntityId, 1, "Test1", optstr_t{"1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 2, "Test1", optstr_t{"1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 3, "Test1", optstr_t{"1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 4, "Test1", optstr_t{"1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 5, "Test1", optstr_t{"1"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "Test2", NullOpt, optstr_t{"Value2"} });
    }

    template<class W, class EIDF, class E>
    void FloatS1DTest(W & writer, EIDF & eidf, E & expected)
    {
        auto entityId = eidf();
        auto expEntityId = GetExpectedEntityId(entityId);
        FloatS1D v1 {5, 1.25};
        FloatS1D v2 {UTL_VOID};
        writer.WriteSV(entityId, "Test1", v1);
        writer.WriteSV(entityId, "Test2", v2, "Value2");

        expected.emplace_back(typename E::value_type { expEntityId, 1, "Test1", optstr_t{"1.25"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 2, "Test1", optstr_t{"1.25"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 3, "Test1", optstr_t{"1.25"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 4, "Test1", optstr_t{"1.25"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 5, "Test1", optstr_t{"1.25"}, NullOpt });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "Test2", NullOpt, optstr_t{"Value2"} });
    }

    template<class W, class EIDF, class E>
    void FloatS1DTest2(W & writer, EIDF & eidf, E & expected)
    {
        auto entityId = eidf();
        auto expEntityId = GetExpectedEntityId(entityId);
        FloatS1D v1 {5, 1.125};
        writer.WriteSV(entityId, "Test1", v1, "FloatS1D{5,1.125}");

        expected.emplace_back(typename E::value_type { expEntityId, 1, "Test1", optstr_t{"1.125"}, optstr_t{"FloatS1D{5,1.125}"} });
        expected.emplace_back(typename E::value_type { expEntityId, 2, "Test1", optstr_t{"1.125"}, optstr_t{"FloatS1D{5,1.125}"} });
        expected.emplace_back(typename E::value_type { expEntityId, 3, "Test1", optstr_t{"1.125"}, optstr_t{"FloatS1D{5,1.125}"} });
        expected.emplace_back(typename E::value_type { expEntityId, 4, "Test1", optstr_t{"1.125"}, optstr_t{"FloatS1D{5,1.125}"} });
        expected.emplace_back(typename E::value_type { expEntityId, 5, "Test1", optstr_t{"1.125"}, optstr_t{"FloatS1D{5,1.125}"} });
    }

    template<class W, class EIDF, class E>
    void TimeTest(W & writer, EIDF & eidf, E & expected)
    {
        using namespace boost::posix_time;
        typedef boost::date_time::c_local_adjustor<ptime> local_adj;

        time_t tv = time(nullptr);

        auto utc_t = from_time_t(tv);
        auto local_t = local_adj::utc_to_local(utc_t);

        auto utcStr = to_iso_extended_string(utc_t);
        auto localStr = to_iso_extended_string(local_t);

        {
            auto entityId = eidf();
            auto expEntityId = GetExpectedEntityId(entityId);
            writer.WriteUTCTime(entityId, 0, "UTC Test1", tv);
            writer.WriteUTCTime(entityId, 0, "UTC Test2", tv, "Value2");

            expected.emplace_back(typename E::value_type { expEntityId, 0, "UTC Test1", utcStr, NullOpt });
            expected.emplace_back(typename E::value_type { expEntityId, 0, "UTC Test2", utcStr, optstr_t{"Value2"} });
        }
        {
            auto entityId = eidf();
            auto expEntityId = GetExpectedEntityId(entityId);
            writer.WriteLocalTime(entityId, 0, "LocalTime Test1", tv);
            writer.WriteLocalTime(entityId, 0, "LocalTime Test2", tv, "Value2");

            expected.emplace_back(typename E::value_type { expEntityId, 0, "LocalTime Test1", localStr, NullOpt });
            expected.emplace_back(typename E::value_type { expEntityId, 0, "LocalTime Test2", localStr, optstr_t{"Value2"} });
        }
    }

    template<class W, class EIDF, class E>
    void OtherTests(W & writer, EIDF & eidf, E & expected)
    {
        auto entityId = eidf();
        auto expEntityId = GetExpectedEntityId(entityId);
        writer.WriteUUID(entityId, 0, "UUID", "Value2");
        Flush(writer);
        writer.WriteValue2(entityId, 0, "OnlyValue2", "Value2");
        Flush(writer);
        writer.Write(entityId, 0, "empty value", nullptr, "Value2");
        Flush(writer);
        writer.Write(entityId, 0, "std::string", std::string("Test"), "Value2");
        Flush(writer);
        writer.Write(entityId, 0, "std::string empty", std::string(), "Value2");
        Flush(writer);
        writer.WriteSV(entityId, 0, "StringS", StringS("Test"), "Value2");
        Flush(writer);
        writer.WriteSV(entityId, 0, "StringS void", StringS(UTL_VOID), "Value2");
        Flush(writer);

        expected.emplace_back(typename E::value_type { expEntityId, 0, "UUID", optstr_t{"UUID"}, optstr_t{"Value2"} });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "OnlyValue2", NullOpt, optstr_t{"Value2"} });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "empty value", NullOpt, optstr_t{"Value2"} });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "std::string", optstr_t{"Test"}, optstr_t{"Value2"} });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "std::string empty", NullOpt, optstr_t{"Value2"} });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "StringS", optstr_t{"Test"}, optstr_t{"Value2"} });
        expected.emplace_back(typename E::value_type { expEntityId, 0, "StringS void", NullOpt, optstr_t{"Value2"} });
    }

    template<class W, class EIDF, class E>
    void AllTests(W & writer, EIDF & eidf, E & expected)
    {
        auto PrimitiveTests = [&]()
        {
            PrimitiveTest(writer, eidf, expected, static_cast<int>(-42));
            PrimitiveTest(writer, eidf, expected, static_cast<unsigned>(42));
            PrimitiveTest(writer, eidf, expected, static_cast<int64_t>(-42));
            PrimitiveTest(writer, eidf, expected, static_cast<float>(0.5));
            PrimitiveTest(writer, eidf, expected, static_cast<double>(0.25));
            PrimitiveTest(writer, eidf, expected, "string example");

            PrimitiveArrTest(writer, eidf, expected, std::vector<int>{-2, -1, 0, 1, 2});
            PrimitiveArrTest(writer, eidf, expected, std::vector<unsigned>{0, 1, 2, 3, 4});
            PrimitiveArrTest(writer, eidf, expected, std::vector<int64_t>{-1, 0, 1});
            PrimitiveArrTest(writer, eidf, expected, std::vector<float>{0.5, 0.25, 0.125});
            PrimitiveArrTest(writer, eidf, expected, std::vector<double>{0.5, 0.25, 0.125, 0.625, 0.3125});
            
            TimeTest(writer, eidf, expected);
            OtherTests(writer, eidf, expected);
        };
        auto SVTests = [&]()
        {
            IntSTest(writer,        eidf, expected);
            UnsignedSTest(writer,   eidf, expected);
            FloatSTest(writer,      eidf, expected);
            IntS1DTest(writer,      eidf, expected);
            UnsignedS1DTest(writer, eidf, expected);
            FloatS1DTest(writer,    eidf, expected);
            FloatS1DTest2(writer,   eidf, expected);
        };
        
        for(size_t it = 0; it < 50; ++it)
        {
            PrimitiveTests();
            SVTests();
        }
    }
}

BOOST_AUTO_TEST_SUITE(SQL)

BOOST_AUTO_TEST_CASE(Write)
{
    expected_vector_type expected;

    // Define some lambdas for building up the test
    // This one verifies the data in the db file is correct
    auto verifyExpected = [&]()
    {
        // Opening it read-write avoids -wal and -shm files sticking around
        SQLite::Database db {"test.db", SQLite::OPEN_READWRITE};
        SQLite::Statement stmt {db, "select * from ritdb1 order by sequence"};
        auto it = expected.begin(), end = expected.end();
        size_t row = 0;
        while(stmt.executeStep())
        {
            BOOST_REQUIRE(it != end);
            auto const & expected = *it;

            BOOST_TEST_INFO("Row: " << row << " Column: entityId"); BOOST_REQUIRE_EQUAL(std::get<RIT_ENTITY_ID> (expected), stmt.getColumn(1).getInt64());
            BOOST_TEST_INFO("Row: " << row << " Column: indexId");  BOOST_REQUIRE_EQUAL(std::get<RIT_INDEX_ID>  (expected), stmt.getColumn(2).getInt64());
            BOOST_TEST_INFO("Row: " << row << " Column: name");     BOOST_REQUIRE_EQUAL(std::get<RIT_NAME>      (expected), stmt.getColumn(3).getString());
            auto & value = std::get<RIT_VALUE>(expected);
            if (!value || *value != "UUID")
            {
                BOOST_TEST_INFO("Row: " << row << " Column: value" );
                BOOST_REQUIRE_EQUAL(value, GetValue(stmt.getColumn(4)));
            }
            BOOST_TEST_INFO("Row: " << row << " Column: value2");   BOOST_REQUIRE_EQUAL(std::get<RIT_VALUE2>    (expected), GetValue(stmt.getColumn(5)));

            ++it;
            ++row;
        }
    };
    
    BOOST_REQUIRE_EQUAL(0, stgcore::Licensing::NumberOfKeysCheckedOut("RITDatabase"));
    BOOST_REQUIRE_EQUAL(0, stgcore::Licensing::NumberOfKeysCheckedOut("RITStream"));
    
    RITDatabaseWriter writer;
    BOOST_REQUIRE_EQUAL(writer.GetNewEntityID(), -1);
    BOOST_REQUIRE(!writer.Valid());
    writer.Open("test.db", true);
    {
        RITDatabaseWriter writer2 { "test2.db", true };
        
        BOOST_REQUIRE_EQUAL(1, stgcore::Licensing::NumberOfKeysCheckedOut("RITDatabase"));
        BOOST_REQUIRE_EQUAL(0, stgcore::Licensing::NumberOfKeysCheckedOut("RITStream"));
    }

    BOOST_REQUIRE_EQUAL(1, stgcore::Licensing::NumberOfKeysCheckedOut("RITDatabase"));
    BOOST_REQUIRE_EQUAL(0, stgcore::Licensing::NumberOfKeysCheckedOut("RITStream"));

    BOOST_REQUIRE(writer.Valid());

    {
        GetNewEntityID<decltype(writer)> eidf { writer };
        // Write out once
        AllTests(writer, eidf, expected);

        // Verify
        writer.FlushDatabase();
        writer.Close();
        verifyExpected();

        // Second write
        writer.Open("test.db");
        AllTests(writer, eidf, expected);

        // Verify
        writer.FlushDatabase();
        writer.Close();
        verifyExpected();

        BOOST_REQUIRE(!writer.Valid());

        // Reopen without dropping table
        writer.Open("test.db");
        BOOST_REQUIRE(writer.Valid());

        AllTests(writer, eidf, expected);

        writer.Close();
        BOOST_REQUIRE(!writer.Valid());

        verifyExpected();
    }

    // Test RITdbInterface helper class, RITRows:

    {
        RITRows::Entity e1 { StringS("Test") };
        RITRows::Entity e2 { "Test" };
        BOOST_REQUIRE_EQUAL(e1.GetHash(), e2.GetHash());
        BOOST_REQUIRE_EQUAL(e1.GetTestNumber(), e2.GetTestNumber());
    }

    writer.Open("test.db");
    BOOST_REQUIRE(writer.Valid());
    {
        {
            RITRows rows;

            int64_t separatorId = writer.GetNewEntityID();
            int64_t startId = separatorId;
            {
                GetEntity eidf {"Entity1", separatorId};
                AllTests(rows, eidf, expected);
                separatorId = eidf.count;
            }
            {
                GetEntity eidf {"Entity2", separatorId};
                AllTests(rows, eidf, expected);
            }
            separatorId = startId;
            {
                GetEntity eidf {"Entity1", separatorId};
                AllTests(rows, eidf, expected);
                separatorId = eidf.count;
            }
            {
                GetEntity eidf {"Entity2", separatorId};
                AllTests(rows, eidf, expected);
            }
            writer.Write(rows);
        }
        
        // Test writing out Entities as values
        {
            RITRows rows;
            int64_t separatorId = writer.GetNewEntityID();

            RITRows::Entity ent1 {"Entity1", separatorId+1};
            RITRows::Entity ent2 {"Entity2", separatorId+2};
            RITRows::Entity ent3 {"Entity3", separatorId+3};

            RITRows::EntityOrIndex ent2idx {ent2};
            
            auto expEntityId1 = GetExpectedEntityId(ent1);
            auto expEntityId2 = GetExpectedEntityId(ent2);
            auto expEntityId3 = GetExpectedEntityId(ent3);

            std::array<RITRows::Entity, 3> entities { ent1, ent2, ent3 };
            auto pair = std::make_pair(entities.data(), entities.data() + entities.size());

            rows.Write(ent1, ent2, "Entities", ent3, nullptr);
            rows.Write(ent1, ent2idx, "Entities", ent3, "Value2");
            rows.Write(ent1, "Entities", pair);
            rows.Write(ent1, "Entities", pair, "Value2");

            optstr_t entityValue = boost::lexical_cast<std::string>(expEntityId3);

            expected.emplace_back(typename expected_vector_type::value_type { expEntityId1, expEntityId2, "Entities", entityValue, NullOpt });
            expected.emplace_back(typename expected_vector_type::value_type { expEntityId1, expEntityId2, "Entities", entityValue, optstr_t{"Value2"} });

            size_t it = 1;
            for(auto && val : entities)
            {
                std::string strVal = boost::lexical_cast<std::string>(GetExpectedEntityId(val));
                expected.emplace_back(typename expected_vector_type::value_type { expEntityId1, it, "Entities", strVal, NullOpt });
                ++it;
            }
            it = 1;
            for(auto && val : entities)
            {
                std::string strVal = boost::lexical_cast<std::string>(GetExpectedEntityId(val));
                expected.emplace_back(typename expected_vector_type::value_type { expEntityId1, it, "Entities", strVal, optstr_t{"Value2"} });
                ++it;
            }
            writer.Write(rows);        
        }
    }
    writer.Close();

    BOOST_REQUIRE_EQUAL(0, stgcore::Licensing::NumberOfKeysCheckedOut("RITDatabase"));
    BOOST_REQUIRE_EQUAL(0, stgcore::Licensing::NumberOfKeysCheckedOut("RITStream"));

    verifyExpected();

    BOOST_REQUIRE_EQUAL(UTL::RITInterface::GetNumStreams(), 0);
    BOOST_REQUIRE_EQUAL(UTL::RITInterface::GetNumWriteableStreams(), 0);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(MQTT)

BOOST_AUTO_TEST_CASE(Write)
{
    expected_vector_type expected;

    std::string uniqueTopic = "RITdbTest/";
    uniqueTopic += RITWriterBase::GetUuid();

    mqtt::client mc { "tcp://localhost:1883", RITWriterBase::GetUuid() };
    mc.connect();
    BOOST_REQUIRE(mc.is_connected());
    mc.subscribe(uniqueTopic + "/+");
    mc.start_consuming();
    
    {
        BOOST_REQUIRE_EQUAL(0, stgcore::Licensing::NumberOfKeysCheckedOut("RITDatabase"));
        BOOST_REQUIRE_EQUAL(0, stgcore::Licensing::NumberOfKeysCheckedOut("RITStream"));
        
        RITStreamWriter writer;
        BOOST_REQUIRE(!writer.Valid());
        BOOST_REQUIRE_EQUAL(-1, writer.GetNewEntityID());
        writer.Subscribe("tcp://localhost:1883");
        RITStreamWriter writer2 { "tcp://localhost:1883" };
        
        BOOST_REQUIRE_EQUAL(0, stgcore::Licensing::NumberOfKeysCheckedOut("RITDatabase"));
        BOOST_REQUIRE_EQUAL(1, stgcore::Licensing::NumberOfKeysCheckedOut("RITStream"));
        
        BOOST_REQUIRE(writer.Valid());
        
        GetNewEntityID<decltype(writer)> eidf { writer };

        AllTests(writer, eidf, expected);

        writer.FlushStream(uniqueTopic + "/AllTests");
    }

    {
        RITStreamWriter writer;
        writer.Subscribe("tcp://localhost:99999", "FakeClientId");
        BOOST_REQUIRE_EXCEPTION(writer.WriteValue2(0, 0, "Name", "Value2"), std::runtime_error, is_exception{"Failed to connect to MQTT broker. Please verify the broker is running on: tcp://localhost:99999"});
        writer.WriteValue2(0, 0, "Name", "Value2"); // Only expect one exception
    }

    BOOST_REQUIRE_EQUAL(0, stgcore::Licensing::NumberOfKeysCheckedOut("RITDatabase"));
    BOOST_REQUIRE_EQUAL(0, stgcore::Licensing::NumberOfKeysCheckedOut("RITStream"));

    auto msg = mc.consume_message();
    mc.stop_consuming();

    BOOST_REQUIRE(msg);
    BOOST_REQUIRE_EQUAL(uniqueTopic + "/AllTests", msg->get_topic());

    auto & payload = msg->get_payload_ref();
    BOOST_REQUIRE(!payload.empty());

    namespace cbor = tao::json::cbor;
    namespace json = tao::json;

    json::value data = cbor::from_string(payload.str());
    
    BOOST_REQUIRE(data.is_object());
    auto & object = data.get_object();
    auto & rows = object["rows"].get_array();
    BOOST_REQUIRE(!rows.empty());


    auto rowIt = rows.begin(), rowEnd = rows.end();
    auto expIt = expected.begin(), expEnd = expected.end();
    size_t rowId = 0;
    for(; expIt != expEnd;)
    {
        BOOST_REQUIRE(rowIt != rowEnd);
        auto & expRow = *expIt;
        auto row = rowIt->get_array();
        BOOST_REQUIRE(!row.empty());
        auto entityId = row[1].get_unsigned();
        auto indexId = row[2].get_unsigned();
        auto & name = row[3].get_string();
        auto & value = row[4];
        auto & value2 = row[5];

        optstr_t o_value2;
        if (value2.is_string())
            o_value2 = value2.get_string();

        if (value.is_array())
        {
            auto & arr = value.get_array();
            size_t index = 1;
            for(auto & value : arr)
            {
                BOOST_REQUIRE(expIt != expEnd);
                auto & expRow = *expIt;
                BOOST_TEST_INFO("Row: " << rowId << " Column: entityId");
                BOOST_REQUIRE_EQUAL(std::get<RIT_ENTITY_ID>(expRow), entityId);
                BOOST_TEST_INFO("Row: " << rowId << " Column: indexId");
                BOOST_REQUIRE_EQUAL(std::get<RIT_INDEX_ID>(expRow), index);
                BOOST_REQUIRE_EQUAL(0, indexId);
                BOOST_TEST_INFO("Row: " << rowId << " Column: name");
                BOOST_REQUIRE_EQUAL(std::get<RIT_NAME>(expRow), name);


                optstr_t o_value;

                if (!value.is_null())
                {
                    if (value.is_string())
                        o_value = value.get_string();
                    else
                        o_value = json::to_string(value);
                }
                BOOST_TEST_INFO("Row: " << rowId << " Column: value");
                BOOST_REQUIRE_EQUAL(std::get<RIT_VALUE>(expRow), o_value);
                
                BOOST_TEST_INFO("Row: " << rowId << " Column: value2");
                BOOST_REQUIRE_EQUAL(std::get<RIT_VALUE2>(expRow), o_value2);

                ++expIt;
                ++index;
            }
        }
        else
        {
            BOOST_TEST_INFO("Row: " << rowId << " Column: entityId");
            BOOST_REQUIRE_EQUAL(std::get<RIT_ENTITY_ID>(expRow), entityId);
            BOOST_TEST_INFO("Row: " << rowId << " Column: indexId");
            BOOST_REQUIRE_EQUAL(std::get<RIT_INDEX_ID>(expRow), indexId);
            BOOST_TEST_INFO("Row: " << rowId << " Column: name");
            BOOST_REQUIRE_EQUAL(std::get<RIT_NAME>(expRow), name);
            
            optstr_t o_value;
            if (!value.is_null())
            {
                if (value.is_string())
                    o_value = value.get_string();
                else
                    o_value = json::to_string(value);
            }
            BOOST_TEST_INFO("Row: " << rowId << " Column: value");
            auto & value = std::get<RIT_VALUE>(expRow);
            if (!value || *value != "UUID")
                BOOST_REQUIRE_EQUAL(std::get<RIT_VALUE>(expRow), o_value);

            BOOST_TEST_INFO("Row: " << rowId << " Column: value2");
            BOOST_REQUIRE_EQUAL(std::get<RIT_VALUE2>(expRow), o_value2);

            ++expIt;
        }

        ++rowId;
        ++rowIt;
    }
    BOOST_REQUIRE(rowIt == rowEnd);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(OtherTests)

BOOST_AUTO_TEST_CASE(Time)
{
    using namespace boost::posix_time;
    typedef boost::date_time::c_local_adjustor<ptime> local_adj;

    time_t tv = time(nullptr);

    auto utc_t = from_time_t(tv);
    auto local_t = local_adj::utc_to_local(utc_t);

    auto utcStr = to_iso_extended_string(utc_t);
    auto localStr = to_iso_extended_string(local_t);
    
    BOOST_REQUIRE_EQUAL(RITWriterBase::GetUTCTime(tv), utcStr);
    BOOST_REQUIRE_EQUAL(RITWriterBase::GetLocalTime(tv), localStr);
}


BOOST_AUTO_TEST_CASE(DocExamples)
{
    RITRows rows;
    using Entity = RITRows::Entity;
    using EntityOrIndex = RITRows::EntityOrIndex;
    
    // Write an integer value:
    rows.Write("SUBSTRATE_EVENT", 0, "SLOT_NUMBER", 1);
    
    // Write an entityID value:
    rows.Write("Entity1", "Entity2", "EXAMPLE_REFERENCE", Entity("Entity3"), "Value2");
    // "Entity1" for an Entity is equivalent to Entity("Entity1", -1) which will
    // be a different EntityID than Entity("Entity1", 1) because of the second 
    // argument being 1 instead of -1:
    rows.Write(Entity("Entity1", 1), EntityOrIndex("Entity2"), "EXAMPLE_REFERENCE", Entity("Entity3"), "Value2");
    
    // Write the current local and UTC times:
    rows.WriteLocalTime("Entity1", -1, "LOCAL_TIME", time(nullptr));
    rows.WriteUTCTime("Entity1", -1, "UTC_TIME", time(nullptr));
    
    // Write only value2:
    rows.Write("Entity1", -1, "VALUE2", nullptr, "Value2's value");
    rows.WriteValue2("Entity1", -1, "VALUE2", "Value2's value");

    // Write a UUID:
    rows.WriteUUID("Entity1", -1, "UUID");

    // Write an SV:
    FloatS fs(0.125);
    rows.WriteSV("Entity1", -1, "FloatS1D", fs);
    // Arrays will autogenerate the index column:
    FloatS1D fs1d(10, 1.125);
    rows.WriteSV("Entity1", "FloatS1D", fs1d);

    // Write an array using pointers to the start and end of the array:
    // Vector of size 4 with the values 1, 2, 3, and 4:
    std::vector<int> vec { 1, 2, 3, 4 }; 
    rows.Write("Entity1", "Vector", std::make_pair(vec.data(), vec.data()+vec.size()));

    RITInterface::Write(rows);

    // Compile time check only, no need to execute:
    [](RITWriterBase & writer)
    {
        using EntityID = RITWriterBase::EntityID;

        EntityID eid = writer.GetEntityID("Entity1");
        // If the ID already exists, don't write any new rows for it:
        if (!eid.IsNew())
            return;

        // Write an integer value:
        writer.Write(eid, 0, "SLOT_NUMBER", 1);

        // Write the current local and UTC times:
        writer.WriteLocalTime(eid, -1, "LOCAL_TIME", time(nullptr));
        writer.WriteUTCTime(eid, -1, "UTC_TIME", time(nullptr));

        // Write only value2:
        writer.Write(eid, -1, "VALUE2", nullptr, "Value2's value");
        writer.WriteValue2(eid, -1, "VALUE2", "Value2's value");

        // Write a UUID:
        writer.WriteUUID(eid, -1, "UUID");

        // Write an SV:
        FloatS fs(0.125);
        writer.WriteSV(eid, -1, "FloatS1D", fs);
        // Arrays will autogenerate the index column:
        FloatS1D fs1d(10, 1.125);
        writer.WriteSV(eid, "FloatS1D", fs1d);

        // Write an array using pointers to the start and end of the array:
        // Vector of size 4 with the values 1, 2, 3, and 4:
        std::vector<int> vec { 1, 2, 3, 4 }; 
        writer.Write(eid, "Vector", std::make_pair(vec.data(), vec.data()+vec.size()));
        
        writer.FlushDatabase();        
    };
}


BOOST_AUTO_TEST_CASE(NoLicenses)
{
    stgcore::Licensing::LoadLicenseRestrictions("/vobs/objects/datalog/unit_test/ritdb/");
    
    BOOST_REQUIRE_EXCEPTION(RITStreamWriter("tcp://localhost:1883"), std::runtime_error, is_exception{"Could not check out RITStream license"});
    BOOST_REQUIRE_EXCEPTION(RITDatabaseWriter("test.db"), std::runtime_error, is_exception{"Could not check out RITDatabase license"});
}

BOOST_AUTO_TEST_SUITE_END()
