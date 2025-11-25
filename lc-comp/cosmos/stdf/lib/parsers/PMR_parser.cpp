#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::PMR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      word() >> // _u2 PMR_INDX
                      word() >> // _u2 CHAN_TYP
                      stdf_str >> // _cn CHAN_NAM
                      stdf_str >> // _cn PHY_NAM
                      stdf_str >> // _cn LOG_NAM
                      byte() >> // _u1 HEAD_NUM
                      byte() )[ParserCallback<Parser>()]; // _u1 SITE_NUM
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<PMR_struct> _val = std::make_shared<PMR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            PMR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            val.PMR_INDX = (unsigned)boost::fusion::at_c<0>(a);
            val.CHAN_TYP = (unsigned)boost::fusion::at_c<1>(a);
            val.CHAN_NAM = boost::fusion::at_c<2>(a);
            val.PHY_NAM  = boost::fusion::at_c<3>(a);
            val.LOG_NAM  = boost::fusion::at_c<4>(a);
            val.HEAD_NUM = (unsigned)boost::fusion::at_c<5>(a);
            val.SITE_NUM = (unsigned)boost::fusion::at_c<6>(a);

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

