#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::PGR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      word() >> // _u2 GRP_INDX
                      stdf_str >> // _cn GRP_NAM
                      word()[qi::_a = qi::_1] >> // _u2 INDX_CNT, stored in local qi::_a for use in PMR_INDX
                      qi::repeat(qi::_a)[word()] )[ParserCallback<Parser>()]; // _kxu2 PMR_INDX
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<PGR_struct> _val = std::make_shared<PGR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            PGR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            val.GRP_INDX = (unsigned)boost::fusion::at_c<0>(a);
            val.GRP_NAM  = boost::fusion::at_c<1>(a);

            int len = (unsigned)boost::fusion::at_c<2>(a);

            val.INDX_CNT = len;
            val.PMR_INDX.resize(len);

            // PMR_INDX is read in as a std::vector into position 3 in 'a':
            for ( int it = 0; it < len; ++it )
                val.PMR_INDX[it] = (unsigned)boost::fusion::at_c<3>(a)[it];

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

