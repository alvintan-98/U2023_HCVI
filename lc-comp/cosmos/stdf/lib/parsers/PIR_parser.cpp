#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::PIR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      byte() >> // _u1 HEAD_NUM
                      byte() )[ParserCallback<Parser>()]; // _u1 SITE_NUM
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<PIR_struct> _val = std::make_shared<PIR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            PIR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            val.HEAD_NUM = (unsigned)boost::fusion::at_c<0>(a);
            val.SITE_NUM = (unsigned)boost::fusion::at_c<1>(a);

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

