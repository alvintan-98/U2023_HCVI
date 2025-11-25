#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::WCR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      dword() >> // _r4 WAFR_SIZ
                      dword() >> // _r4 DIE_HT
                      dword() >> // _r4 DIE_WID
                      byte() >> // _u1 WF_UNITS
                      byte() >> // _c1 WF_FLAT
                      word() >> // _i2 CENTER_X
                      word() >> // _i2 CENTER_Y
                      byte() >> // _c1 POS_X
                      byte() )[ParserCallback<Parser>()]; // _c1 POS_Y
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<WCR_struct> _val = std::make_shared<WCR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            WCR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:

            val.WAFR_SIZ = union_cast<float>(boost::fusion::at_c<0>(a));
            val.DIE_HT   = union_cast<float>(boost::fusion::at_c<1>(a));
            val.DIE_WID  = union_cast<float>(boost::fusion::at_c<2>(a));
            val.WF_UNITS = (unsigned)boost::fusion::at_c<3>(a);
            val.WF_FLAT  = (char)boost::fusion::at_c<4>(a);
            val.CENTER_X = (short)boost::fusion::at_c<5>(a);
            val.CENTER_Y = (short)boost::fusion::at_c<6>(a);
            val.POS_X    = (char)boost::fusion::at_c<7>(a);
            val.POS_Y    = (char)boost::fusion::at_c<8>(a);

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

