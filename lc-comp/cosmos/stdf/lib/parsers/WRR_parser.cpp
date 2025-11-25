#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::WRR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      byte() >> // _u1 HEAD_NUM
                      byte() >> // _u1 SITE_GRP
                      qi::repeat(6)[dword()] >> // _u4 FINISH_T, PART_CNT, RTST_CNT, ABRT_CNT, GOOD_CNT, FUNC_CNT
                      qi::repeat(6)[stdf_str] )[ParserCallback<Parser>()]; // _cn WAFER_ID, FABWF_ID, FRAME_ID, MASK_ID, USR_DESC, EXC_DESC
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<WRR_struct> _val = std::make_shared<WRR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            WRR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            val.HEAD_NUM = (unsigned)boost::fusion::at_c<0>(a);
            val.SITE_GRP = (unsigned)boost::fusion::at_c<1>(a);
            val.FINISH_T = (unsigned)boost::fusion::at_c<2>(a)[0];
            val.PART_CNT = (unsigned)boost::fusion::at_c<2>(a)[1];
            val.RTST_CNT = (unsigned)boost::fusion::at_c<2>(a)[2];
            val.ABRT_CNT = (unsigned)boost::fusion::at_c<2>(a)[3];
            val.GOOD_CNT = (unsigned)boost::fusion::at_c<2>(a)[4];
            val.FUNC_CNT = (unsigned)boost::fusion::at_c<2>(a)[5];
            val.WAFER_ID = boost::fusion::at_c<3>(a)[0];
            val.FABWF_ID = boost::fusion::at_c<3>(a)[1];
            val.FRAME_ID = boost::fusion::at_c<3>(a)[2];
            val.MASK_ID  = boost::fusion::at_c<3>(a)[3];
            val.USR_DESC = boost::fusion::at_c<3>(a)[4];
            val.EXC_DESC = boost::fusion::at_c<3>(a)[5];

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

