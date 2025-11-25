#pragma once
#include "STDFv4.h"
#include <iostream>
#include <vector>
#include <memory>
#include <limits.h>
#include <boost/iostreams/filtering_stream.hpp>
#include <boost/array.hpp>

namespace LTXC
{
    namespace STDFv4
    {
        struct ParseContext;

        class Reader
        {
        public:
            typedef std::shared_ptr<Record> record_ptr_type;
            Reader();
            Reader(std::istream&); // input: file stream
            Reader(const std::string &); // input: filename
            ~Reader();
    
            /*void SetOption(...);
            retval GetOption(...) const;
            */
    
            // Handle stream stuff
            bool OpenStream(std::istream &); // Opens new file from stream
            bool CloseStream(); // Closes the stream, clears the cache (such as the first record context)
            bool ValidStream() const; // True if the stream is valid

            bool eof() const; // True if the reader is done

            int SkipRecords(Record::TYPES TYPE); // Skips through read records of type TYPE
            record_ptr_type NextRecord(); // Returns a Record type for the next record. 
            
            Record::TYPES NextRecordDebug(); // Returns the type of the next record, moves the file position forward

            // Stream accessor
            // For use when needing to clear the EOF bit or other debug access
            std::istream & strm() { return _strm; }
        public:
            enum ENDIAN_TYPE
            {
                BIG,
                LITTLE,
                UNKNOWN
            };
            typedef boost::array<char,USHRT_MAX> buffer_type;

            // Returns what endian type the file opened is
            ENDIAN_TYPE endianness() const
            {
                return _endian;
            }
        private:
            void Initialize();
            boost::iostreams::filtering_istream _strm;

            ENDIAN_TYPE _endian;

            // buffer large enough to read 1 whole record
            buffer_type _buffer;
            record_ptr_type _skiprec;

            std::unique_ptr<ParseContext> _ctx;
        };
    }
}


