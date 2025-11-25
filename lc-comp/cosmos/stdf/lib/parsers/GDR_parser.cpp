#include <internal/STDFv4RecordDeserialize.h>

namespace phx = boost::phoenix;
namespace mpl = boost::mpl;

namespace LTXC
{
    namespace STDFv4
    {
        const Record::TYPES TYPE = Record::GDR;
        

        template<Reader::ENDIAN_TYPE END>
        Parser<END,TYPE>::Parser() : Parser<END,TYPE>::base_type(_parser)
        {
            // C*n parser:
            // Read a byte, store it into local qi::_a and omit it from the output attribute using qi::omit >>
            // Using the qi::_val (return value attribute of type std::string), reserve qi::_a length, and omit from output >>
            // Read in qi::_a qi::char_ types, which is stored directly into qi::_val - the std::string return
            _cnstr = qi::omit[byte()[qi::_a = qi::_1]] >> qi::omit[qi::eps[phx::reserve(qi::_val,qi::_a+1)]] >> qi::repeat(qi::_a)[qi::char_];
            // Same as above but with a std::vector
            _bnvec = qi::omit[byte()[qi::_a = qi::_1]] >> qi::omit[qi::eps[phx::reserve(qi::_val,qi::_a+1)]] >> qi::repeat(qi::_a)[qi::char_];

            // b0 - expects a byte of value '0' followed by nothing. 
            // qi::attr defines the return value as none were seen from the parse itself
            _gb0 = qi::byte_(0) >> qi::omit[qi::attr(_b0())];

            // For the below, each type has a byte prefixing it with the values defined in the GDR section of the STDF spec

            // For example, unsigned byte is '1' followed by the byte:
            _gu1 = qi::byte_(1) >> byte();
            _gu2 = qi::byte_(2) >> word();
            _gu4 = qi::byte_(3) >> dword();
            _gi1 = qi::byte_(4) >> byte();
            _gi2 = qi::byte_(5) >> word();
            _gi4 = qi::byte_(6) >> dword();
            _gr4 = qi::byte_(7) >> bin_float();
            _gr8 = qi::byte_(8) >> bin_double();

            _gcn = qi::byte_(10) >> _cnstr;
            _gbn = qi::byte_(11) >> _bnvec;
            _gdn = qi::byte_(12) >> stdf_dn;

            _gn1 = qi::byte_(13) >> qi::char_;

            // The parser for this reads the number of variant types into qi::_a from the first word()
            // Then repeats an or statement testing for the first byte against the above cases.
            // In the case of _gdn, it passes in the parser context (found in qi::_r1) into the parser for dn.
            _parser = ( 
                
                word()[qi::_a = qi::_1] >>
                qi::repeat(qi::_a)[
                    _gb0 |
                    _gu1 | _gu2 | _gu4 |
                    _gi1 | _gi2 | _gi4 |
                    _gr4 | _gr8 |
                    _gcn | _gbn | _gdn(qi::_r1) | _gn1
                ]
            )[ParserCallback<Parser>()];
        }

        // Varient parser is simple for this - just push them into the GEN_DATA array.
        // The boost::variant<...> type will correctly construct from the base types.
        class varient_visitor : public boost::static_visitor<>
        {
        public:
            varient_visitor(GDR_struct & gdr) : _gdr(gdr) {}

            template<class T>
            void operator()(const T & ot) const
            {
                _gdr.GEN_DATA.push_back(ot);
            }
            void operator()(_b0) const {}
        private:
            GDR_struct & _gdr;
        };

        template<Reader::ENDIAN_TYPE END>
        template<class A, class B, class C>
        void Parser<END,TYPE>::callback(A & a, B & b, C &) const
        {
            // Make a GDR_struct to store the data
            std::shared_ptr<GDR_struct> _val = std::make_shared<GDR_struct>();
            // Get a reference to the return value attribute which is set to the above _val after successful parse
            std::shared_ptr<Record> & _rec = boost::fusion::at_c<0>(b.attributes);

            GDR_struct & val = *_val;
            varient_visitor visitor(val);

            // 'a' stores the attributes from the parse as a fusion sequence, indexed from 0 to N
            // qi::repeat above turned the attribute it returned into a vector of variant types automatically
            // So we just iterate over that vector and apply the variant visitor above to each value, adding them to the GDR record
            for(size_t it = 0; it < boost::fusion::at_c<1>(a).size(); ++it)
            {
                boost::apply_visitor(visitor, boost::fusion::at_c<1>(a)[it]);
            }

            // Set the field count on the GDR to the number of records seen
            val.FLD_CNT = val.GEN_DATA.size();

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

