#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::RDR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      word()[qi::_a = qi::_1] >> // _u2 NUM_BINS - stored into qi::_a local variable for use as the site in the array below
                      qi::repeat(qi::_a)[word()] )[ParserCallback<Parser>()]; // _kxu2 RTST_BIN, vector of size qi::_a
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<RDR_struct> _val = std::make_shared<RDR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            RDR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:
            // qi::repeat is turned into a std::vector for each parse line above

            size_t len = (unsigned)boost::fusion::at_c<0>(a);
            val.NUM_BINS = len;
            val.RTST_BIN.resize(len);

            for ( size_t it = 0; it < len; ++it )
                val.RTST_BIN[it] = (unsigned)boost::fusion::at_c<1>(a)[it];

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

