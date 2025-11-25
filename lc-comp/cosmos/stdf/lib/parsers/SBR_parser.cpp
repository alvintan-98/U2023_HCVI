#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::SBR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      byte() >> // _u1 HEAD_NUM
                      byte() >> // _u1 SITE_NUM
                      word() >> // _u2 SBIN_NUM
                      dword() >> // _u4 SBIN_CNT
                      byte() >> // _c1 SBIN_PF
                      stdf_str )[ParserCallback<Parser>()]; // _cn SBIN_NAM
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<SBR_struct> _val = std::make_shared<SBR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            SBR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            val.HEAD_NUM = (unsigned)boost::fusion::at_c<0>(a);
            val.SITE_NUM = (unsigned)boost::fusion::at_c<1>(a);
            val.SBIN_NUM = (unsigned)boost::fusion::at_c<2>(a);
            val.SBIN_CNT = (unsigned)boost::fusion::at_c<3>(a);
            val.SBIN_PF  = (unsigned)boost::fusion::at_c<4>(a);
            val.SBIN_NAM = boost::fusion::at_c<5>(a);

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

