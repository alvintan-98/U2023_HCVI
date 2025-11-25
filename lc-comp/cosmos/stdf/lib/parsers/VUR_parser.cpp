#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::VUR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      byte()[qi::_a = qi::_1] >> // _u1 UPD_CNT - stored in local 'qi::_a' as it's used as the size for the below array:
                      qi::repeat(qi::_a)[stdf_str] )[ParserCallback<Parser>()]; // _kxcn UPD_NAM
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<VUR_struct> _val = std::make_shared<VUR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            VUR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            int len = (unsigned)boost::fusion::at_c<0>(a);

            val.UPD_CNT  = len;

            // resize all the arrays from the supplied length
            // All the parsed vectors are parsed as std::vector's into the fusion structure for each index from at_c:

            val.UPD_NAM.resize(len);

            for ( int it = 0; it < len; ++it )
                val.UPD_NAM[it] = boost::fusion::at_c<1>(a)[it];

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

