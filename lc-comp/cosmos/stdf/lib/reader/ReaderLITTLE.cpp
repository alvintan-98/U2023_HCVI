#include <internal/STDFv4RecordDeserialize.h>

namespace LTXC
{
    namespace STDFv4
    {
        template<> template<Record::TYPES TYPE>
        std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type(Iterator & first, Iterator & last)
        {
            std::shared_ptr<Record> _rec;
            if (!qi::parse(first,last,Parser<Reader::LITTLE,TYPE>::instance()(boost::phoenix::ref(_ctx)),_rec))
                throw std::runtime_error("Could not parse record");
            return _rec;
        }

        template struct parser_helper<Reader::LITTLE>;
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::PCR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::ATR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::PGR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::PRR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::PMR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::PIR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::TSR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::WIR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::EPS>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::MIR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::SDR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::DTR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::MRR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::SBR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::MPR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::HBR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::PTR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::PLR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::RDR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::WRR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::FTR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::WCR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::GDR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::BPS>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::STR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::VUR>(Iterator &, Iterator &);
        template std::shared_ptr<Record> parser_helper<Reader::LITTLE>::parse_type<Record::PSR>(Iterator &, Iterator &);

        template<>
        void parser_helper<Reader::LITTLE>::loadBrokenSTRParser()
        {
            Parser<Reader::LITTLE,Record::STR>::instance().loadBrokenParser();
        }
    }
}
