#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::PLR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      word()[qi::_a = qi::_1] >> // _u2 GRP_CNT - stored in local 'qi::_a' as it's used as the size for the below arrays:
                      qi::repeat(qi::_a)[word()] >> // _kxu2 GRP_INDX
                      qi::repeat(qi::_a)[word()] >> // _kxu2 GRP_MODE
                      qi::repeat(qi::_a)[byte()] >> // _kxu1 GRP_RADX
                      qi::repeat(qi::_a)[stdf_str] >> // _kxcn PGM_CHAR
                      qi::repeat(qi::_a)[stdf_str] >> // _kxcn RTN_CHAR
                      qi::repeat(qi::_a)[stdf_str] >> // _kxcn PGM_CHAL
                      qi::repeat(qi::_a)[stdf_str] )[ParserCallback<Parser>()]; // _kxcn RTN_CHAL
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<PLR_struct> _val = std::make_shared<PLR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            PLR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            int len = (unsigned)boost::fusion::at_c<0>(a);

            val.GRP_CNT  = len;

            // resize all the arrays from the supplied length
            // All the parsed vectors are parsed as std::vector's into the fusion structure for each index from at_c:

            val.GRP_INDX.resize(len);

            for ( int it = 0; it < len; ++it )
                val.GRP_INDX[it] = (unsigned)boost::fusion::at_c<1>(a)[it];

            val.GRP_MODE.resize(len);

            for ( int it = 0; it < len; ++it )
                val.GRP_MODE[it] = (unsigned)boost::fusion::at_c<2>(a)[it];

            val.GRP_RADX.resize(len);

            for ( int it = 0; it < len; ++it )
                val.GRP_RADX[it] = (unsigned)boost::fusion::at_c<3>(a)[it];

            val.PGM_CHAR.resize(len);

            for ( int it = 0; it < len; ++it )
                val.PGM_CHAR[it] = boost::fusion::at_c<4>(a)[it];

            val.RTN_CHAR.resize(len);

            for ( int it = 0; it < len; ++it )
                val.RTN_CHAR[it] = boost::fusion::at_c<5>(a)[it];

            val.PGM_CHAL.resize(len);

            for ( int it = 0; it < len; ++it )
                val.PGM_CHAL[it] = boost::fusion::at_c<6>(a)[it];

            val.RTN_CHAL.resize(len);

            for ( int it = 0; it < len; ++it )
                val.RTN_CHAL[it] = boost::fusion::at_c<7>(a)[it];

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

