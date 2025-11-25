/*
 *  GDR STDF Test
 */

#include "Test.h"
#include <boost/variant/apply_visitor.hpp>
#define FUSION_MAX_VECTOR_SIZE 20
#define FUSION_MAX_SET_SIZE 20
#include <boost/fusion/include/set.hpp>
#include <boost/fusion/include/vector.hpp>
#include <boost/fusion/include/at_key.hpp>
#include <limits>
#include <array>

BOOST_AUTO_TEST_SUITE (GDR)

bool operator == (_b0, _b0)
{
    return true;
}
bool operator != (_b0, _b0)
{
    return false;
}

template<class T>
struct visitor_verify : public boost::static_visitor<>
{
    visitor_verify (const T & vals, size_t & count) : _vals(vals), _count(count) { }

    template<class OT>
    void operator () (const OT & ot) const
    {
        _count++;
        BOOST_REQUIRE_EQUAL(boost::fusion::at_key<OT>(_vals), ot);
    }
    void operator () (const _n1 & ot) const
    {
        _count++;
        BOOST_REQUIRE(boost::fusion::at_key<_n1>(_vals) == ot);
    }
    void operator () (const _bn & ot) const
    {
        _count++;
        BOOST_REQUIRE(boost::fusion::at_key<_bn>(_vals) == ot);
    }

    const T & _vals;
    size_t & _count;
};

BOOST_AUTO_TEST_CASE (GDR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "GDR_Basic.std" : "");

    GDR_struct gdr;

    _dn dn(10);
    dn.set(3);
    dn.set(5);
    dn.set(7);
    dn.set(9);

    // Can't actually write more than 255 characters:
    _cn cn(1024, 'a');
    _bn bn = boost::assign::list_of(10)(20)(30);

    _i1 i1 = -10;
    _i2 i2 = -521;
    _i4 i4 = -4200000;

    _u1 u1 = 20;
    _u2 u2 = 238;
    _u4 u4 = 987654321;

    _n1 n1 = 10;

    _r4 r4 = 2.4;
    _r8 r8 = 4.2;

    size_t expected_count = 0;

    gdr.GEN_DATA.push_back(i1); ++expected_count;
    gdr.GEN_DATA.push_back(i1); ++expected_count;
    gdr.GEN_DATA.push_back(cn); ++expected_count;
    gdr.GEN_DATA.push_back(bn); ++expected_count;
    gdr.GEN_DATA.push_back(i1); ++expected_count;
    gdr.GEN_DATA.push_back(u1); ++expected_count;
    gdr.GEN_DATA.push_back(i2); ++expected_count;
    gdr.GEN_DATA.push_back(u2); ++expected_count;
    gdr.GEN_DATA.push_back(i4); ++expected_count;
    gdr.GEN_DATA.push_back(n1); ++expected_count;
    gdr.GEN_DATA.push_back(u4); ++expected_count;
    gdr.GEN_DATA.push_back(dn); ++expected_count;
    gdr.GEN_DATA.push_back(r4); ++expected_count;
    gdr.GEN_DATA.push_back(r8); ++expected_count;
    gdr.GEN_DATA.push_back(bn); ++expected_count;
    gdr.GEN_DATA.push_back(i4); ++expected_count;

    gdr.FLD_CNT = gdr.GEN_DATA.size();
    BOOST_REQUIRE_EQUAL(gdr.FLD_CNT, expected_count);

    wr.Write(gdr);
    wr.Flush();
    // In order to have all the fields above, the stream will be this size with the b0 entries added:
    BOOST_REQUIRE_EQUAL(wr.stream().str().size(), 334);

    // Correct the GDR cn entry:
    cn = std::string(255,'a');
    typedef boost::fusion::set<_n1, _i1, _i2, _i4, _u1, _u2, _u4, _r4, _r8, _cn, _bn, _dn> dataset_type;
    dataset_type dataSet(
       n1, i1, i2, i4, u1, u2, u4, r4, r8, cn, bn, dn
       );

    size_t fld_count = 0;
    visitor_verify<dataset_type> verify(dataSet, fld_count);

    BOOST_REQUIRE(!wr.eof());
    {
        record_ptr_type rec_ptr = wr.NextRecord();
        Record & rec = *rec_ptr;

        GDR_struct & gdr = rec.Get<GDR_struct>();

        const _vn_vector & vec = gdr.GEN_DATA;
        _u2 count = gdr.FLD_CNT;
        BOOST_REQUIRE_EQUAL(count, vec.size());
        BOOST_REQUIRE_EQUAL(count, expected_count);

        for (size_t it = 0; it < count; ++it)
        {
            boost::apply_visitor(verify, vec[it]);
        }

    }
    BOOST_REQUIRE(wr.eof());
    BOOST_REQUIRE_EQUAL(fld_count, expected_count);
}

BOOST_AUTO_TEST_CASE (GDR_Alignment)
{
    WriterReader wr(TEST_DEBUG_STDF ? "GDR_Alignment.std" : "");

    GDR_struct gdr;

    _cn cn1 = "Next_I*4";
    _i4 i4 = 12345678;
    _cn cn2 = "Next_I*8";
    _r8 r8 = 12345678;

    size_t expected_count = 0;

    gdr.GEN_DATA.push_back(cn1); ++expected_count;
    gdr.GEN_DATA.push_back(i4); ++expected_count;
    gdr.GEN_DATA.push_back(cn2); ++expected_count;
    gdr.GEN_DATA.push_back(r8); ++expected_count;

    gdr.FLD_CNT = gdr.GEN_DATA.size();
    BOOST_REQUIRE_EQUAL(gdr.FLD_CNT, expected_count);

    // Misalign the GDR with this:
    DTR_struct dtr;
    dtr.TEXT_DAT = "aa";

    wr.Write(dtr);
    wr.Write(gdr);
    wr.Flush();
    // In order to have all the fields above, the stream will be this size with the b0 entries added:
    std::string byteStr = wr.stream().str();

    // Extra set of braces required for CentOS 6 c++0x support.
    std::array<unsigned char, 55> byteArr { {
        /* FAR */ 0x02, 0x00, 0x00, 0x0a, 0x02, 0x04, 
        /* DTR */ 0x03, 0x00, 0x32, 0x1e, 0x02, 0x61, 0x61,
        /* GDR */ 0x26, 0x00, 0x32, 0x0a, 
        /* FLD_CNT */ 0x06, 0x00, 
        /* C*N length 8 */ 0x0a, 0x08, 
         /* Next_I*4 */    0x4e, 0x65, 0x78, 0x74, 0x5f, 0x49, 0x2a, 0x34, 
        /* B*0 padding */ 0x00,
        /* I*4 */ 0x06, 0x4e, 0x61, 0xbc, 0x00, 
        /* C*N length 8 */ 0x0a, 0x08,
         /* Next_R*8 */    0x4e, 0x65, 0x78, 0x74, 0x5f, 0x49, 0x2a, 0x38, 
        /* B*0 padding */ 0x00,
        /* R*8 */ 0x08, 0x00, 0x00, 0x00, 0xc0, 0x29, 0x8c, 0x67, 0x41
    } };

    BOOST_REQUIRE_EQUAL(byteStr.size(), byteArr.size());
    const unsigned char * byteData = reinterpret_cast<const unsigned char*>(byteStr.data());
    BOOST_REQUIRE(std::equal(byteData, byteData+byteStr.size(), byteArr.begin()));

    size_t count = 0;
    BOOST_REQUIRE(!wr.eof());
    {
        wr.NextRecord(); // Skip DTR
        record_ptr_type rec_ptr = wr.NextRecord();
        Record & rec = *rec_ptr;

        GDR_struct & gdr = rec.Get<GDR_struct>();

        const _vn_vector & vec = gdr.GEN_DATA;
        count = gdr.FLD_CNT;
        BOOST_REQUIRE_EQUAL(count, vec.size());
        BOOST_REQUIRE_EQUAL(count, expected_count);
        BOOST_REQUIRE(vec == gdr.GEN_DATA);
    }

    BOOST_REQUIRE(wr.eof());
    BOOST_REQUIRE_EQUAL(count, expected_count);
}

BOOST_AUTO_TEST_CASE (GDR_TestLengthException)
{
    WriterReader wr(TEST_DEBUG_STDF ? "GDR_TestLengthException.std" : "");

    GDR_struct gdr;

    // Absolute max is: std::numeric_limits<unsigned short>::max() - 2 bytes for number of elements
    // One byte per element overhead

    size_t count = (std::numeric_limits<unsigned short>::max() - 2) / 2; // OK, just at the edge

    _i1 i1 = 10;
    for (size_t it = 0; it < count; ++it)
    {
        gdr.GEN_DATA.push_back(i1);
    }
    gdr.FLD_CNT = gdr.GEN_DATA.size();

    try
    {
        wr.Write(gdr);
    }
    catch (std::overflow_error & ex)
    {
        BOOST_CHECK(false);
    }


    // Add one more to go past the limit
    gdr.GEN_DATA.push_back(i1);
    gdr.FLD_CNT = gdr.GEN_DATA.size();

    bool caught = false;
    try
    {
        wr.Write(gdr);
    }
    catch (std::overflow_error & ex)
    {
        caught = true;
    }
    BOOST_REQUIRE_EQUAL(caught, true);

    // Should not need to flush/rest the stream here - the exception should force a buffer flush

    // Verify first GDR record went in OK:
    BOOST_REQUIRE(!wr.eof());
    {
        record_ptr_type rec_ptr = wr.NextRecord();
        Record & rec = *rec_ptr;

        GDR_struct & gdr = rec.Get<GDR_struct>();

        const _vn_vector & vec = gdr.GEN_DATA;
        BOOST_REQUIRE_EQUAL(count, gdr.FLD_CNT);
        BOOST_REQUIRE_EQUAL(count, vec.size());
    }
    BOOST_REQUIRE(wr.eof());
}

BOOST_AUTO_TEST_SUITE_END ()

