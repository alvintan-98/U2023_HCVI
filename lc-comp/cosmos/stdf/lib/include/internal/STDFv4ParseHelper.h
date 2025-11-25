#pragma once
#include <STDFv4Reader.h>
#include <iostream>

#define FUSION_MAX_VECTOR_SIZE 50

#include <internal/STDFv4FirstRecordContext.h>

#include <boost/spirit/include/qi.hpp>
#include <boost/fusion/include/adapt_struct.hpp>
#include <boost/spirit/include/qi_binary.hpp>
#include <boost/scope_exit.hpp>

// Helper
namespace LTXC
{
    namespace STDFv4
    {
        namespace spirit = boost::spirit;
        namespace qi = boost::spirit::qi;
        namespace phx = boost::phoenix;

        template<class OUT, class IN>
        OUT union_cast(IN v)
        {
            union
            {
                IN _in;
                OUT _out;
            } u;
            u._in = v;
            return u._out;
        }

        // Used for spirit parser
        template<Reader::ENDIAN_TYPE END> struct EndianHelper
        {
        };

        template<> struct EndianHelper<Reader::LITTLE>
        {
            typedef const boost::spirit::byte_type byte_type;
            typedef const boost::spirit::word_type  word_type;
            typedef const boost::spirit::dword_type  dword_type;
            typedef const boost::spirit::qword_type  qword_type;
            typedef const boost::spirit::bin_float_type bin_float_type;
            typedef const boost::spirit::bin_double_type bin_double_type;

            static inline byte_type &  byte()
            {
                return spirit::byte_;
            }
            static inline word_type &  word()
            {
                return spirit::word;
            }
            static inline dword_type & dword()
            {
                return spirit::dword;
            }
            static inline qword_type & qword()
            {
                return spirit::qword;
            }
            static inline bin_float_type & bin_float()
            {
                return spirit::bin_float;
            }
            static inline bin_double_type & bin_double()
            {
                return spirit::bin_double;
            }
        };

        template<> struct EndianHelper<Reader::BIG>
        {
            typedef const boost::spirit::byte_type byte_type;
            typedef const boost::spirit::big_word_type  word_type;
            typedef const boost::spirit::big_dword_type  dword_type;
            typedef const boost::spirit::big_qword_type  qword_type;
            typedef const boost::spirit::big_bin_float_type bin_float_type;
            typedef const boost::spirit::big_bin_double_type bin_double_type;

            static inline byte_type &  byte()
            {
                return spirit::byte_;
            }
            static inline word_type &  word()
            {
                return spirit::big_word;
            }
            static inline dword_type & dword()
            {
                return spirit::big_dword;
            }
            static inline qword_type & qword()
            {
                return spirit::big_qword;
            }
            static inline bin_float_type & bin_float()
            {
                return spirit::big_bin_float;
            }
            static inline bin_double_type & bin_double()
            {
                return spirit::big_bin_double;
            }
        };

    }
}

// Structs
namespace LTXC
{
    namespace STDFv4
    {
        struct RecordHeader
        {
            boost::uint16_t length;
            union
            {
                boost::uint16_t _lookup;
                struct
                {
                    boost::uint8_t type;
                    boost::uint8_t subtype;
                };
            };
        };
    }
}
// Adapt structs to Fusion
BOOST_FUSION_ADAPT_STRUCT(
                         LTXC::STDFv4::RecordHeader,
                         (boost::uint16_t, length)
                         (boost::uint8_t, type)
                         (boost::uint8_t, subtype))

// Parsers
namespace LTXC
{
    namespace STDFv4
    {
        template<Reader::ENDIAN_TYPE END, typename Iterator>
        struct ParseRecordHeader : EndianHelper<END>, qi::grammar<Iterator, RecordHeader()>
        {
            using EndianHelper<END>::word;
            using EndianHelper<END>::byte;
            ParseRecordHeader() : ParseRecordHeader::base_type(_parser)
            {
                _parser = word() >> byte() >> byte();
            }
            qi::rule<Iterator,RecordHeader()> _parser;

            static ParseRecordHeader & instance()
            {
                static ParseRecordHeader _instance;
                return _instance;
            }

        };
    }
}

namespace LTXC
{
    namespace STDFv4
    {
        void LoadBrokenSTRParser();

        struct ParseContext
        {
            FirstRecordContext frc;
            struct DebugContext
            {
                DebugContext(
                            bool _debug = false,
                            std::ostream & _ostrm = std::cout
                            ) : debug(_debug), ostrm(_ostrm)
                {
                }
                bool debug;
                std::ostream & ostrm;
            } dbc;
            Reader::ENDIAN_TYPE endianness;
        };

        template<Reader::ENDIAN_TYPE END>
        struct parser_helper
        {
            typedef typename Reader::buffer_type Buffer;
            typedef typename Buffer::iterator Iterator;
            typedef ParseContext Context;

            parser_helper(std::istream & strm, Buffer & buffer, Context & ctx) : _strm(strm),_buffer(buffer), _ctx(ctx)
            {
            }

            Record::TYPES read_header()
            {
                Iterator first = _buffer.begin(), last = first + sizeof(RecordHeader);
                try
                {
                    _strm.read(first,sizeof(RecordHeader));
                }
                catch ( std::exception & )
                {
                    throw std::runtime_error("Ran out of bytes for STDF record header");
                }

                if ( !qi::parse(first,last,ParseRecordHeader<END,Iterator>::instance(),hdr) )
                    throw std::runtime_error("Invalid record header");

                return static_cast<Record::TYPES>(hdr.type | (hdr.subtype << 8));
            }

            std::shared_ptr<Record> read_record(Record::TYPES val)
            {
                std::shared_ptr<Record> _rec;
                Iterator first = _buffer.begin(), last = first + hdr.length;

                first = _buffer.begin();
                try
                {
                    _strm.read(first,hdr.length);
                }
                catch ( std::exception & )
                {
                    throw std::runtime_error("Ran out of bytes for STDF record");
                }

                switch ( val )
                {
                case Record::PCR: _rec = parse_type<Record::PCR>(first,last); break;
                case Record::ATR: _rec = parse_type<Record::ATR>(first,last); break;
                case Record::PGR: _rec = parse_type<Record::PGR>(first,last); break;
                case Record::PRR: _rec = parse_type<Record::PRR>(first,last); break;
                case Record::PMR: _rec = parse_type<Record::PMR>(first,last); break;
                case Record::PIR: _rec = parse_type<Record::PIR>(first,last); break;
                case Record::TSR: _rec = parse_type<Record::TSR>(first,last); break;
                case Record::WIR: _rec = parse_type<Record::WIR>(first,last); break;
                case Record::EPS: _rec = parse_type<Record::EPS>(first,last); break;
                case Record::MIR: _rec = parse_type<Record::MIR>(first,last); break;
                case Record::SDR: _rec = parse_type<Record::SDR>(first,last); break;
                case Record::DTR: _rec = parse_type<Record::DTR>(first,last); break;
                case Record::MRR: _rec = parse_type<Record::MRR>(first,last); break;
                case Record::SBR: _rec = parse_type<Record::SBR>(first,last); break;
                case Record::MPR: _rec = parse_type<Record::MPR>(first,last); break;
                case Record::HBR: _rec = parse_type<Record::HBR>(first,last); break;
                case Record::PTR: _rec = parse_type<Record::PTR>(first,last); break;
                case Record::PLR: _rec = parse_type<Record::PLR>(first,last); break;
                case Record::RDR: _rec = parse_type<Record::RDR>(first,last); break;
                case Record::WRR: _rec = parse_type<Record::WRR>(first,last); break;
                case Record::FTR: _rec = parse_type<Record::FTR>(first,last); break;
                case Record::WCR: _rec = parse_type<Record::WCR>(first,last); break;
                case Record::GDR: _rec = parse_type<Record::GDR>(first,last); break;
                case Record::BPS: _rec = parse_type<Record::BPS>(first,last); break;
                case Record::VUR: _rec = parse_type<Record::VUR>(first,last); break;
                case Record::PSR: _rec = parse_type<Record::PSR>(first,last); break;
                case Record::STR:
                {
                    // STR had a bug with some records that should had been omitted.
                    try
                    {
                        _rec = parse_type<Record::STR>(first,last);
                    }
                    catch(std::exception &)
                    {
                        loadBrokenSTRParser();
                        _rec = parse_type<Record::STR>(first,last);
                    }
                    break;
                }
                default: throw std::runtime_error("Unknown record type found");
                }

                return _rec;
            }

            void loadBrokenSTRParser();

            std::shared_ptr<Record> parse()
            {
                std::shared_ptr<Record> rec = read_record(read_header());
                while(rec -> IsContinued()) {
                    std::shared_ptr<Record> cont_rec = read_record(read_header());
                    rec -> Append(cont_rec);
                }
                return rec;
            }

            Record::TYPES parse_debug()
            {
                Record::TYPES type = read_header();

                bool & debug = _ctx.dbc.debug;

                BOOST_SCOPE_EXIT_TPL( (&debug) )
                {
                    debug = false;
                } BOOST_SCOPE_EXIT_END;
                _ctx.dbc.debug = true;

                read_record(type);

                return type;
            }

            std::pair<int,std::shared_ptr<Record> > skip(Record::TYPES type)
            {
                std::pair<int,std::shared_ptr<Record> > retVal;
                retVal.first = 0;
                Record::TYPES val = Record::NO_TYPE;
                Iterator first = _buffer.begin();

                for ( val = read_header(); !eof() && val == type; val = read_header() )
                {
                    ++retVal.first;
                    first = _buffer.begin();
                    try
                    {
                        _strm.read(first,hdr.length);
                    }
                    catch ( std::exception & )
                    {
                        throw std::runtime_error("Ran out of bytes for STDF record");
                    }
                }
                if ( val != type && val != Record::NO_TYPE )
                {
                    retVal.second = read_record(val);
                }
                return retVal;
            }

            template<Record::TYPES TYPE>
            std::shared_ptr<Record> parse_type(Iterator & first, Iterator & last);

        private:
            bool eof()
            {
                try
                {
                    _strm.peek();
                }
                catch ( boost::iostreams::filtering_istream::failure & )
                {
                    if ( _strm.eof() )
                        return true;
                    throw;
                }
                return _strm.eof();
            }
            RecordHeader hdr;
            std::istream & _strm;
            Buffer & _buffer;
            Context & _ctx;
        };

        // extern template struct parser_helper<Reader::BIG>;
        // extern template struct parser_helper<Reader::LITTLE>;
    }
}
