#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::HBR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      byte() >> // _u1 HEAD_NUM
                      byte() >> // _u1 SITE_NUM
                      word() >> // _u2 HBIN_NUM
                      dword() >> // _u4 HBIN_CNT
                      byte() >> // _c1 HBIN_PF
                      stdf_str )[ParserCallback<Parser>()]; // _cn HBIN_NAM
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<HBR_struct> _val = std::make_shared<HBR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            HBR_struct & val = *_val;

            val.HEAD_NUM = (unsigned)boost::fusion::at_c<0>(a);
            val.SITE_NUM = (unsigned)boost::fusion::at_c<1>(a);
            val.HBIN_NUM = (unsigned)boost::fusion::at_c<2>(a);
            val.HBIN_CNT = (unsigned)boost::fusion::at_c<3>(a);
            val.HBIN_PF  = (unsigned)boost::fusion::at_c<4>(a);
            val.HBIN_NAM = boost::fusion::at_c<5>(a);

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

