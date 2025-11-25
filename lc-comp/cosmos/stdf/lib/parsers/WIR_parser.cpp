#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::WIR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      byte() >> // _u1 HEAD_NUM
                      byte() >> // _u1 SITE_GRP
                      dword() >> // _u4 START_T
                      stdf_str )[ParserCallback<Parser>()]; // _cn WAFER_ID
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<WIR_struct> _val = std::make_shared<WIR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            WIR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            val.HEAD_NUM = (unsigned)boost::fusion::at_c<0>(a);
            val.SITE_GRP = (unsigned)boost::fusion::at_c<1>(a);
            val.START_T  = (unsigned)boost::fusion::at_c<2>(a);
            val.WAFER_ID = boost::fusion::at_c<3>(a);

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
            static Parser<END,Record::WIR> _instance;
            return _instance;
        }

        template struct Parser<Reader::LITTLE,Record::WIR>;
        template struct Parser<Reader::BIG,Record::WIR>;
    }
}

