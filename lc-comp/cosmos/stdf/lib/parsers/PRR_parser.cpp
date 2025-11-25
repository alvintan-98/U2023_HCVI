#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::PRR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      qi::repeat(3)[byte()] >> // _u1 HEAD_NUM, SITE_NUM; _b1 PART_FLG
                      qi::repeat(5)[word()] >> // _u2 NUM_TEST, HARD_BIN, SOFT_BIN; _i2 X_COORD, Y_COORD
                      dword() >> // _u4 TEST_T
                      qi::repeat(3)[stdf_str] )[ParserCallback<Parser>()]; // _cn PART_ID, PART_TXT; _bn PART_FIX
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<PRR_struct> _val = std::make_shared<PRR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            PRR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:
            // qi::repeat is turned into a std::vector for each parse line above

            val.HEAD_NUM = (unsigned)boost::fusion::at_c<0>(a)[0];
            val.SITE_NUM = (unsigned)boost::fusion::at_c<0>(a)[1];
            val.PART_FLG = (char)boost::fusion::at_c<0>(a)[2];
            val.NUM_TEST = (unsigned)boost::fusion::at_c<1>(a)[0];
            val.HARD_BIN = (unsigned)boost::fusion::at_c<1>(a)[1];
            val.SOFT_BIN = (unsigned)boost::fusion::at_c<1>(a)[2];
            val.X_COORD  = (short)boost::fusion::at_c<1>(a)[3];
            val.Y_COORD  = (short)boost::fusion::at_c<1>(a)[4];
            val.TEST_T   = (unsigned)boost::fusion::at_c<2>(a);
            val.PART_ID  = boost::fusion::at_c<3>(a)[0];
            val.PART_TXT = boost::fusion::at_c<3>(a)[1];

            // _bn field read in as a _cn (std::string), so convert it into a std::vector<char>
            std::vector<char> tmp(boost::fusion::at_c<3>(a)[2].begin(), boost::fusion::at_c<3>(a)[2].end());
            val.PART_FIX.swap(tmp);

            _rec = _val;
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::debug(A &, B & b, C &) const
        {
            ParseContext & _ctx = boost::fusion::at_c<1>(b.attributes);
            ParseContext::DebugContext & _dbc = _ctx.dbc;
            std::ostream & strm = _dbc.ostrm;

            strm << TYPE << std::endl;
        }

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE> & Parser<END,TYPE>::instance()
        {
            static Parser<END,TYPE> _instance;
            return _instance;
        }

        template struct Parser<Reader::LITTLE,TYPE>;
        template struct Parser<Reader::BIG,TYPE>;
    }
}

