#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::TSR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      qi::repeat(3)[byte()] >> // _u1 HEAD_NUM, SITE_NUM; _c1 TEST_TYP
                      qi::repeat(4)[dword()] >> // _u4 TEST_NUM, EXEC_CNT, FAIL_CNT, ALRM_CNT
                      qi::repeat(3)[stdf_str] >> // _cn TEST_NAM, SEQ_NAME, TEST_LBL
                      byte() >> // _b1 OPT_FLAG
                      qi::repeat(5)[dword()] )[ParserCallback<Parser>()]; // _r4 TEST_TIM, TEST_MIN, TEST_MAX, TST_SUMS, TST_SQRS
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<TSR_struct> _val = std::make_shared<TSR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            TSR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c, which for the above structure holds a vector for all the qi::repeats

            val.HEAD_NUM = (unsigned)boost::fusion::at_c<0>(a)[0];
            val.SITE_NUM = (unsigned)boost::fusion::at_c<0>(a)[1];
            val.TEST_TYP = (char)boost::fusion::at_c<0>(a)[2];
            val.TEST_NUM = (unsigned)boost::fusion::at_c<1>(a)[0];
            val.EXEC_CNT = (unsigned)boost::fusion::at_c<1>(a)[1];
            val.FAIL_CNT = (unsigned)boost::fusion::at_c<1>(a)[2];
            val.ALRM_CNT = (unsigned)boost::fusion::at_c<1>(a)[3];
            val.TEST_NAM = boost::fusion::at_c<2>(a)[0];
            val.SEQ_NAME = boost::fusion::at_c<2>(a)[1];
            val.TEST_LBL = boost::fusion::at_c<2>(a)[2];
            val.OPT_FLAG = _cbitset(static_cast<unsigned long long>(boost::fusion::at_c<3>(a)));
            val.TEST_TIM = union_cast<float>(boost::fusion::at_c<4>(a)[0]);
            val.TEST_MIN = union_cast<float>(boost::fusion::at_c<4>(a)[1]);
            val.TEST_MAX = union_cast<float>(boost::fusion::at_c<4>(a)[2]);
            val.TST_SUMS = union_cast<float>(boost::fusion::at_c<4>(a)[3]);
            val.TST_SQRS = union_cast<float>(boost::fusion::at_c<4>(a)[4]);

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

