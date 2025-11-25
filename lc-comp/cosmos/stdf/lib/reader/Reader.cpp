#include <internal/STDFv4ParseHelper.h>
#include <boost/iostreams/device/file.hpp>

#include <byteswap.h>


namespace io = boost::iostreams;

typedef std::istream::pos_type pos_type;

namespace LTXC
{
    namespace STDFv4
    {
        
        Reader::Reader() : _strm(),_endian(UNKNOWN), _ctx(new ParseContext())
        {
        }

        Reader::Reader(std::istream& strm) : _strm(),_endian(UNKNOWN), _ctx(new ParseContext())
        {
            if ( !strm.good() )
                throw std::ios_base::failure("Bad file stream");

            _strm.push(strm);
            _strm.exceptions(std::ifstream::eofbit | std::ifstream::failbit | std::ifstream::badbit);
            Initialize();
        }

        Reader::Reader(const std::string & file) : _strm(),_endian(UNKNOWN), _ctx(new ParseContext())
        {
            io::file_source source(file,std::ios::in|std::ios::binary);
            if ( !source.is_open() )
                throw std::ios_base::failure(std::string("Could not open file '") + file + "'");
            _strm.push(source);
            _strm.set_auto_close(true);
            _strm.unsetf(std::ios_base::skipws);
            _strm.exceptions(std::ifstream::eofbit | std::ifstream::failbit | std::ifstream::badbit);
            Initialize();
        }

        Reader::~Reader()
        {
        }

        bool Reader::OpenStream(std::istream & strm)
        {
            CloseStream();
            if ( !strm.good() )
                throw std::ios_base::failure("Bad file stream");

            _strm.push(strm);
            _strm.exceptions(std::ifstream::eofbit | std::ifstream::failbit | std::ifstream::badbit);
            Initialize();
            return true;
        }
        
        bool Reader::CloseStream()
        {
            if ( !_strm.empty() )
            {
                _strm.reset();
                return true;
            }
            _ctx.reset(new ParseContext());
            return false;
        }

        bool Reader::eof() const
        {
            try
            {
                const_cast<Reader*>(this)->_strm.peek();
            }
            catch ( boost::iostreams::filtering_istream::failure & )
            {
                if ( _strm.eof() )
                    return true;
                throw;
            }
            return _strm.eof();
        }

        bool Reader::ValidStream() const
        {
            return(!_strm.empty() && _strm.good());
        }

        int Reader::SkipRecords(Record::TYPES TYPE)
        {
            if ( _skiprec && _skiprec->Type() != TYPE )
                return 0;
            else
            {
                std::pair<int,record_ptr_type> ret;

                if ( _endian == LITTLE )
                    ret = parser_helper<LITTLE>(_strm,_buffer,*_ctx).skip(TYPE);
                else
                    ret = parser_helper<BIG>(_strm,_buffer,*_ctx).skip(TYPE);

                _skiprec = ret.second;
                return ret.first;
            }
        }

        Reader::record_ptr_type Reader::NextRecord()
        {
            if ( _skiprec )
            {
                record_ptr_type tmp = _skiprec;
                _skiprec.reset();
                return tmp;
            }

            if ( _endian == LITTLE )
            {
                return parser_helper<LITTLE>(_strm,_buffer,*_ctx).parse();
            }
            else
            {
                return parser_helper<BIG>(_strm,_buffer,*_ctx).parse();
            }

            return Reader::record_ptr_type(static_cast<Record*>(NULL));
        }

        Record::TYPES Reader::NextRecordDebug()
        {
            if ( _skiprec )
            {
                return Record::NO_TYPE;
            }

            if ( _endian == LITTLE )
            {
                return parser_helper<LITTLE>(_strm,_buffer,*_ctx).parse_debug();
            }
            else
            {
                return parser_helper<BIG>(_strm,_buffer,*_ctx).parse_debug();
            }

            return Record::NO_TYPE;
        }

        void Reader::Initialize()
        {
            using std::cout;
            using std::endl;
            if ( ValidStream() && _endian == UNKNOWN )
            {
                struct FAR_record
                {
                    RecordHeader _hdr;
                    _u1 _cpu;
                    _u1 _ver;
                } __attribute__((packed));

                try
                {
                    _strm.read(_buffer.begin(),sizeof(FAR_record));
                }
                catch ( std::exception & )
                {
                    throw std::runtime_error("Invalid input - failed to read enough bytes for the FAR record");
                }

                FAR_record & rec = *reinterpret_cast<FAR_record*>(_buffer.begin());

                if ( rec._hdr._lookup != Record::FAR )
                    throw std::runtime_error("First record not a FAR record");

                switch ( rec._cpu )
                {
                case 0:
                    throw std::runtime_error("PDP-11 unsupported");
                case 1:
                    _endian = BIG;
                    _ctx->endianness = BIG;
                    rec._hdr.length = __bswap_16(rec._hdr.length);
                    break;
                case 2:
                    _endian = LITTLE;
                    _ctx->endianness = LITTLE;
                    break;
                default:
                    throw std::runtime_error("Unknown CPU type");
                }

                if ( rec._hdr.length != 2 )
                    throw std::runtime_error("Corrupt FAR header - length != 2");
            }
        }
    }
}
