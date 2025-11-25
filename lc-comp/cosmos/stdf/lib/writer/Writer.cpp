#include <internal/STDFv4FirstRecordContext.h>
#include <boost/iostreams/device/file.hpp>
#include <boost/iostreams/stream.hpp>
#include <boost/iostreams/concepts.hpp>
#include <boost/iostreams/filter/gzip.hpp>



const static size_t BUFFER_SIZE = 1024*1024;

namespace io = boost::iostreams;

class fileno_sink : public io::sink {
public:
    fileno_sink(int fd) : _fd(fd) {}
    std::streamsize write(const char* s, std::streamsize n)
    {
        return ::write(_fd,s,n);
    }

    int _fd;
};

namespace LTXC
{
    namespace STDFv4
    {
        Writer::Writer() : _strm(), _ctx(new FirstRecordContext()), _pos()
        {
        }

        Writer::Writer(std::ostream& strm) : _strm(), _ctx(new FirstRecordContext()), _pos()
        {
            _strm.push(strm, BUFFER_SIZE);
            _strm.set_auto_close(false);
        }

        Writer::Writer(const std::string & file) : _strm(), _ctx(new FirstRecordContext()), _pos()
        {
            _strm.push(io::file_sink(file,std::ios::out|std::ios::binary), BUFFER_SIZE);
            _strm.set_auto_close(true);
        }

        Writer::~Writer()
        {
        }

        void Writer::SetStream(std::ostream & strm)
        {
            if (!_strm.empty())
            {
                _strm.flush();
                _strm.reset();
            }
            _ctx.reset(new FirstRecordContext());
            _strm.push(strm, BUFFER_SIZE);
            _strm.set_auto_close(false);
            _pos = 0;
        }

        void Writer::SetStream(int fd, bool gzip)
        {
            if (!_strm.empty())
            {
                _strm.flush();
                _strm.reset();
            }
            _ctx.reset(new FirstRecordContext());
            if (gzip)
                _strm.push(io::gzip_compressor());
            _strm.push(fileno_sink(fd), BUFFER_SIZE);
            _strm.set_auto_close(false);
            _pos = 0;
        }

        void Writer::OpenStream(const std::string & file)
        {
            if (!_strm.empty())
            {
                _strm.flush();
                _strm.reset();
            }
            _ctx.reset(new FirstRecordContext());
            _strm.push(io::file_sink(file,std::ios::out|std::ios::binary), BUFFER_SIZE);
            _strm.set_auto_close(true);
            _pos = 0;
        }

        void Writer::ResetStream()
        {
            if (!_strm.empty())
            {
                _strm.flush();
                _strm.reset();
            }
            _ctx.reset(new FirstRecordContext());
            _pos = 0;
        }

        void Writer::FlushStream()
        {
            if (!_strm.empty())
                _strm.flush();
        }
        inline std::ostream & operator<<(std::ostream & ar, const serialize_context & ctx)
        {
            Record const & rec = boost::get<0>(ctx);
            Writer & writer = boost::get<1>(ctx);
            switch(rec.Type())
            {
            case Record::NO_TYPE: break;
            case Record::CUSTOM_TYPE: rec.serialize_custom(ar, writer); break;
            case Record::PCR: static_cast<PCR_struct const &>(rec).serialize(ar, writer); break;
            case Record::ATR: static_cast<ATR_struct const &>(rec).serialize(ar, writer); break;
            case Record::PGR: static_cast<PGR_struct const &>(rec).serialize(ar, writer); break;
            case Record::PRR: static_cast<PRR_struct const &>(rec).serialize(ar, writer); break;
            case Record::PMR: static_cast<PMR_struct const &>(rec).serialize(ar, writer); break;
            case Record::PIR: static_cast<PIR_struct const &>(rec).serialize(ar, writer); break;
            case Record::TSR: static_cast<TSR_struct const &>(rec).serialize(ar, writer); break;
            case Record::WIR: static_cast<WIR_struct const &>(rec).serialize(ar, writer); break;
            case Record::EPS: static_cast<EPS_struct const &>(rec).serialize(ar, writer); break;
            case Record::MIR: static_cast<MIR_struct const &>(rec).serialize(ar, writer); break;
            case Record::SDR: static_cast<SDR_struct const &>(rec).serialize(ar, writer); break;
            case Record::DTR: static_cast<DTR_struct const &>(rec).serialize(ar, writer); break;
            case Record::MRR: static_cast<MRR_struct const &>(rec).serialize(ar, writer); break;
            case Record::SBR: static_cast<SBR_struct const &>(rec).serialize(ar, writer); break;
            case Record::MPR: static_cast<MPR_struct const &>(rec).serialize(ar, writer); break;
            case Record::HBR: static_cast<HBR_struct const &>(rec).serialize(ar, writer); break;
            case Record::PTR: static_cast<PTR_struct const &>(rec).serialize(ar, writer); break;
            case Record::PLR: static_cast<PLR_struct const &>(rec).serialize(ar, writer); break;
            case Record::RDR: static_cast<RDR_struct const &>(rec).serialize(ar, writer); break;
            case Record::WRR: static_cast<WRR_struct const &>(rec).serialize(ar, writer); break;
            case Record::FAR: static_cast<FAR_struct const &>(rec).serialize(ar, writer); break;
            case Record::FTR: static_cast<FTR_struct const &>(rec).serialize(ar, writer); break;
            case Record::WCR: static_cast<WCR_struct const &>(rec).serialize(ar, writer); break;
            case Record::GDR: static_cast<GDR_struct const &>(rec).serialize(ar, writer); break;
            case Record::BPS: static_cast<BPS_struct const &>(rec).serialize(ar, writer); break;
            case Record::VUR: static_cast<VUR_struct const &>(rec).serialize(ar, writer); break;
            case Record::PSR: static_cast<PSR_struct const &>(rec).serialize(ar, writer); break;
            case Record::STR: static_cast<STR_struct const &>(rec).serialize(ar, writer); break;
            }
            return ar;
        }

        int Writer::Write(const Record & rec)
        {
            if (_strm.empty())
                throw std::ios_base::failure("No stream to write to");

            try
            {
                _strm << serialize_context(rec,*this);
            }
            // If an exception happens, flush the stream to ensure all good data is written
            catch (std::exception & ex)
            {
                FlushStream();
                throw;
            }
            return 1;
        }

        FirstRecordContext & Writer::context()
        {
            return *_ctx;
        }
    }
}
