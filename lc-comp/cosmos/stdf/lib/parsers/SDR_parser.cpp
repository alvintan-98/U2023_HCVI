#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::SDR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      byte() >> // _u1 HEAD_NUM
                      byte() >> // _u1 SITE_GRP
                      byte()[qi::_a = qi::_1] >> // _u1 SITE_CNT - stored in local qi::_a for use in array below
                      qi::repeat(qi::_a)[byte()] >> // _kxu1 SITE_NUM, vector of size 'qi::_a'
                      qi::repeat(16)[stdf_str] )[ParserCallback<Parser>()]; // _cn HAND_TYP -> EXTR_ID, see full list in spec or below
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<SDR_struct> _val = std::make_shared<SDR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            SDR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:
            // qi::repeat is turned into a std::vector for each parse line above

            val.HEAD_NUM = (unsigned)boost::fusion::at_c<0>(a);
            val.SITE_GRP = (unsigned)boost::fusion::at_c<1>(a);

            size_t len = (unsigned)boost::fusion::at_c<2>(a);
            val.SITE_CNT = len;
            val.SITE_NUM.resize(len);

            for ( size_t it = 0; it < len; ++it )
                val.SITE_NUM[it] = (unsigned)boost::fusion::at_c<3>(a)[it];

            val.HAND_TYP = boost::fusion::at_c<4>(a)[0];
            val.HAND_ID  = boost::fusion::at_c<4>(a)[1];
            val.CARD_TYP = boost::fusion::at_c<4>(a)[2];
            val.CARD_ID  = boost::fusion::at_c<4>(a)[3];
            val.LOAD_TYP = boost::fusion::at_c<4>(a)[4];
            val.LOAD_ID  = boost::fusion::at_c<4>(a)[5];
            val.DIB_TYP  = boost::fusion::at_c<4>(a)[6];
            val.DIB_ID   = boost::fusion::at_c<4>(a)[7];
            val.CABL_TYP = boost::fusion::at_c<4>(a)[8];
            val.CABL_ID  = boost::fusion::at_c<4>(a)[9];
            val.CONT_TYP = boost::fusion::at_c<4>(a)[10];
            val.CONT_ID  = boost::fusion::at_c<4>(a)[11];
            val.LASR_TYP = boost::fusion::at_c<4>(a)[12];
            val.LASR_ID  = boost::fusion::at_c<4>(a)[13];
            val.EXTR_TYP = boost::fusion::at_c<4>(a)[14];
            val.EXTR_ID  = boost::fusion::at_c<4>(a)[15];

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

