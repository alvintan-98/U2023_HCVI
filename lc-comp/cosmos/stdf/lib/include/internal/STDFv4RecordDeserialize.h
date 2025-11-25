#pragma once

#include <iostream>
#include <iterator>
#include <sstream>
#include <limits.h>

#include <STDFv4.h>

#include <internal/STDFv4ParseHelper.h>

#include <boost/fusion/sequence/intrinsic/at_c.hpp>
#include <boost/fusion/include/at_c.hpp>
#include <boost/fusion/container/vector.hpp>
#include <boost/fusion/include/vector.hpp>

#include <boost/phoenix/core.hpp>
#include <boost/phoenix/operator.hpp>
#include <boost/phoenix/stl.hpp>
#include <boost/phoenix/bind.hpp>
#include <boost/phoenix/statement.hpp>
#include <boost/phoenix/object.hpp>
#include <boost/phoenix/function.hpp>

// Helper
namespace LTXC
{
    namespace STDFv4
    {
        // Write separate spirit parsers for strings and dynamic bitsets
        BOOST_SPIRIT_TERMINAL(stdf_str);
        BOOST_SPIRIT_TERMINAL(stdf_dn);


    }
}

// Custom parsers

namespace boost_unison { namespace spirit
    {
        // This is setup for the custom parsers, following spirit documentation
        template <> struct use_terminal<qi::domain, LTXC::STDFv4::tag::stdf_str> : mpl::true_
        {
        };
        template <> struct use_terminal<qi::domain, LTXC::STDFv4::tag::stdf_dn> : mpl::true_
        {
        };
    }}

namespace LTXC
{
    namespace STDFv4
    {
        // We only have one type of parser iterator, no need for others
        typedef Reader::buffer_type::iterator ParserIterator;

        struct stdf_str_parser : boost::spirit::qi::primitive_parser<stdf_str_parser>
        {
            // Return type from the parser is going to be a std::string
            template <typename Context, typename Iterator>
            struct attribute
            {
                typedef std::string type;
            };

            template <typename Iterator, typename Context, typename Skipper, typename Attribute>
            bool parse(Iterator& first, Iterator const& last, Context&, Skipper const&, Attribute& attr) const
            {
                unsigned char len = 0;
                Iterator save = first;

                // Parse the first byte of the data and put it in len - the length of the string
                if ( !qi::parse(first,last,qi::byte_,len) )
                {
                    first = save;
                    return false;
                }

                // Create the string with the size from above - no need to resize multiple times
                std::string str(len,'\0');
                for ( unsigned char it = 0; it < len; ++it )
                {
                    // Parse the char's into the string
                    if ( !qi::parse(first,last,qi::char_,str[it]) )
                    {
                        first = save;
                        return false;
                    }
                }
                // Safely swaps the value from 'str' into the attribute 'attr'
                // 'return types' from parsing are named attributes in Spirit
                boost::spirit::traits::swap_impl(str, attr);
                return true;
            }

            // Basic required debug method
            template <typename Context>
            boost::spirit::info what(Context&) const
            {
                return boost::spirit::info("stdf_str");
            }
        };

        struct stdf_dn_parser : boost::spirit::qi::primitive_parser<stdf_dn_parser>
        {
            // Return type of the dn parser is the _dn dynamic bitset type
            template <typename Context, typename Iterator>
            struct attribute
            {
                typedef _dn type;
            };

            template <typename Iterator, typename Context, typename Skipper, typename Attribute>
            bool parse(Iterator& first, Iterator const& last, Context& ctx, Skipper const&, Attribute& attr) const
            {
                ParseContext & _ctx = boost::fusion::at_c<1>(ctx.attributes);

                unsigned bits = 0;
                Iterator save = first;

                // Depending on endianness, read the word in for the number of bits.
                if (!((_ctx.endianness == Reader::BIG && qi::parse(first,last,qi::big_word,bits)) ||
                     (_ctx.endianness == Reader::LITTLE && qi::parse(first,last,qi::little_word,bits))))
                {
                    first = save;
                    return false;
                }

                // Calculate the number of bytes in the bitset
                unsigned len = (bits + 7) / 8;
                _dn ret;

                // Like C*n above, read the bytes in, append them to the dynamic bitset
                // See boost::dynamic_bitset for details on append
                for ( unsigned it = 0; it < len; ++it )
                {
                    unsigned char buf;
                    if ( !qi::parse(first,last,qi::char_,buf) )
                    {
                        first = save;
                        return false;
                    }
                    ret.append(buf);
                }
                // Tell the bitset how big it really is
                ret.resize(bits);
                // Put the bitset into the attribute
                boost::spirit::traits::swap_impl(ret, attr);
                return true;
            }

            // Required debug method
            template <typename Context>
            boost::spirit::info what(Context&) const
            {
                return boost::spirit::info("stdf_dn");
            }
        };
    }
}

namespace boost_unison { namespace spirit { namespace qi
        {
            // Required setup for the above 2 parsers for spirit to make them callable
            // within the parsers
            template <typename Modifiers>
            struct make_primitive<LTXC::STDFv4::tag::stdf_str, Modifiers>
            {
                typedef LTXC::STDFv4::stdf_str_parser result_type;

                result_type operator()(unused_type, unused_type) const
                {
                    return result_type();
                }
            };

            template <typename Modifiers>
            struct make_primitive<LTXC::STDFv4::tag::stdf_dn, Modifiers>
            {
                typedef LTXC::STDFv4::stdf_dn_parser result_type;

                result_type operator()(unused_type, unused_type) const
                {
                    return result_type();
                }
            };
        }}}



// Parsers
namespace LTXC
{
    namespace STDFv4
    {

        // Sends the spirit data (a,b,c) to the individual parser for type T
        // debug support here is supported but not fully implemented into something
        // more useful
        template<class T>
        struct ParserCallback
        {
            template<class A, class B, class C>
            void operator()(A & a, B & b, C & c) const
            {
                ParseContext & _ctx = boost::fusion::at_c<1>(b.attributes);
                if ( !_ctx.dbc.debug )
                    T::instance().callback(a,b,c);
                else
                    T::instance().debug(a,b,c);
            }
        };

        // Below, the parsers follow boost::spirit::qi syntax for parsing
        // The EndianHelper parent defines some parsers depending on endianness (BIG/LITTLE) so the parsers
        // don't have to do anything themselves. The 'using EndianHelper*' statements pull these in.
        // This means there are, codewise, 2 copies of each parser. One for little endian, one for big endian.

        // The qi::grammar parent is part of boost::spirit::qi to define a parser, including required contexts for the parser
        // Extra arguments in this parameter can define local variables used in the parsing syntax, return types, etc.
        // std::shared_ptr<Record>(ParseContext&) is read as: this parser returns type std::shared_ptr<Record>
        // and accepts, to the parser argument list, a ParseContext&.

        // qi::rule stores the actual parser defined in each CPP file.
        // There is only ever one instance of each parser (per endian type), used above in T::instance()

        template<Reader::ENDIAN_TYPE END, Record::TYPES TYPE> struct Parser;

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::MIR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::MRR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::ATR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::PCR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::HBR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::SBR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::PMR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        // PGR, PLR, and similar parsers require the unsigned local seen here: qi::locals<unsigned>
        // for storing the length of an array used later in the parser

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::PGR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> >
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> > _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::PLR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> >
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> > _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::RDR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> >
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> > _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::SDR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> >
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> > _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::WIR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::WRR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::WCR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::PIR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::PRR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::TSR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::PTR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        // MPR, FTR, PTR require multiple locals to store for multiple kx* arrays

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::MPR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned,unsigned> >
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned,unsigned> > _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::FTR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned,unsigned,unsigned> >
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned,unsigned,unsigned> > _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::STR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned,unsigned,unsigned,unsigned> >
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned,unsigned,unsigned,unsigned> > _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            void loadBrokenParser(); // SPR173531

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::BPS> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::EPS> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::VUR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> >
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> > _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::PSR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> >
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> > _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        // GDR is complicated
        // This was split into separate rules for each type supported by GDR
        // Only the dynamic bitset parser for these required the ParseContext for the endianness

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::GDR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> >
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            using EndianHelper<END>::bin_float;
            using EndianHelper<END>::bin_double;
            Parser();

            qi::rule<ParserIterator, std::string(), qi::locals<unsigned char> > _cnstr;
            qi::rule<ParserIterator, std::vector<char>(), qi::locals<unsigned char> > _bnvec;

            qi::rule<ParserIterator, _b0()> _gb0;
            qi::rule<ParserIterator, _u1()> _gu1;
            qi::rule<ParserIterator, _u2()> _gu2;
            qi::rule<ParserIterator, _u4()> _gu4;
            qi::rule<ParserIterator, _i1()> _gi1;
            qi::rule<ParserIterator, _i2()> _gi2;
            qi::rule<ParserIterator, _i4()> _gi4;
            qi::rule<ParserIterator, _r4()> _gr4;
            qi::rule<ParserIterator, _r8()> _gr8;

            qi::rule<ParserIterator, _cn()> _gcn;
            qi::rule<ParserIterator, _bn()> _gbn;
            qi::rule<ParserIterator, _dn(ParseContext&)> _gdn;
            qi::rule<ParserIterator, _n1()> _gn1;

            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&), qi::locals<unsigned> > _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

        template<Reader::ENDIAN_TYPE END>
        struct Parser<END,Record::DTR> : EndianHelper<END>, qi::grammar<ParserIterator, std::shared_ptr<Record>(ParseContext&)>
        {
            using EndianHelper<END>::byte;
            using EndianHelper<END>::word;
            using EndianHelper<END>::dword;
            using EndianHelper<END>::qword;
            Parser();
            qi::rule<ParserIterator,std::shared_ptr<Record>(ParseContext&)> _parser;

            template<class A, class B, class C> void callback(A & a, B & b, C & c) const;
            template<class A, class B, class C> void debug(A & a, B & b, C & c) const;

            static Parser & instance();
        };

    }
}
