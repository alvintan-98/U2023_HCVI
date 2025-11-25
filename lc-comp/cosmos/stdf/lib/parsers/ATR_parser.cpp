#include <internal/STDFv4RecordDeserialize.h>


namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::ATR;

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            // ATR record is simple: 
            _parser = (
                      dword() >> // _u4 MOD_TIM
                      stdf_str )[ParserCallback<Parser>()]; // _cn CMD_LINE
        }

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            std::shared_ptr<ATR_struct> _val = std::make_shared<ATR_struct>();
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            ATR_struct & val = *_val;

            // Grab the first value from the above parser for MOD_TIM, and the 2nd for CMD_LINE
            // boost::spirit automatically creates a structure based on the parser with the types of the parsers
            // dword() thus needs to be cast to the correct type
            val.MOD_TIM = (unsigned)boost::fusion::at_c<0>(a);
            val.CMD_LINE = boost::fusion::at_c<1>(a);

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

