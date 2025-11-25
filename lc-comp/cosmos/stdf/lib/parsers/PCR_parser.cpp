#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::PCR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      byte() >> // _u1 HEAD_NUM
                      byte() >> // _u1 SITE_NUM
                      dword() >> // _u4 PART_CNT
                      dword() >> // _u4 RTST_CNT
                      dword() >> // _u4 ABRT_CNT
                      dword() >> // _u4 GOOD_CNT
                      dword() )[ParserCallback<Parser>()]; // _u4 FUNC_CNT
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<PCR_struct> _val = std::make_shared<PCR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            PCR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            val.HEAD_NUM = (unsigned)boost::fusion::at_c<0>(a);
            val.SITE_NUM = (unsigned)boost::fusion::at_c<1>(a);
            val.PART_CNT = (unsigned)boost::fusion::at_c<2>(a);
            val.RTST_CNT = (unsigned)boost::fusion::at_c<3>(a);
            val.ABRT_CNT = (unsigned)boost::fusion::at_c<4>(a);
            val.GOOD_CNT = (unsigned)boost::fusion::at_c<5>(a);
            val.FUNC_CNT = (unsigned)boost::fusion::at_c<6>(a);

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

