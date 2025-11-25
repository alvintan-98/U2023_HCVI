#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::MRR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            _parser = (
                      dword() >> // _u4 FINISH_TIME
                      byte() >>  // _c1 DISP_COD
                      stdf_str >> // _cn USR_DESC
                      stdf_str )[ParserCallback<Parser>()]; // _cn EXC_DESC
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<MRR_struct> _val = std::make_shared<MRR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            MRR_struct & val = *_val;
            // above parser is turned into a compile-time data structure indexed using at_c:
            val.FINISH_T = (unsigned)boost::fusion::at_c<0>(a);
            val.DISP_COD = (unsigned)boost::fusion::at_c<1>(a);
            val.USR_DESC = boost::fusion::at_c<2>(a);
            val.EXC_DESC = boost::fusion::at_c<3>(a);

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

