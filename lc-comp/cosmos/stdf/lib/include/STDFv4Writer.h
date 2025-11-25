#pragma once
#include "STDFv4.h"
#include <iostream>
#include <boost/iostreams/filtering_stream.hpp>

namespace LTXC
{
    namespace STDFv4
    {
        struct FirstRecordContext;
        class Record;

        class Writer
        {
        public:
            Writer();
            Writer(std::ostream&); // Uses provided stream for output
            Writer(const std::string &); // Opens filename for output
            ~Writer();
    
            /*void SetOption(...);
            retval GetOption(...) const;
            */
    
            // Handle stream stuff
            // Sets the output stream
            void SetStream(std::ostream &); // Sets the stream to output to
            void SetStream(int fd, bool gzip = false); // Sets the file descriptor to output to, supports gzip
            // Clears the output stream
            void ResetStream();

            void OpenStream(const std::string &);

            void FlushStream();
            
            int Write(const Record &);
        private:
            boost::iostreams::filtering_ostream _strm;

            FirstRecordContext & context();

            std::unique_ptr<FirstRecordContext> _ctx;
            std::streampos _pos;

            // friends
            friend class PCR_struct;
            friend class ATR_struct;
            friend class PGR_struct;
            friend class PRR_struct;
            friend class PMR_struct;
            friend class PIR_struct;
            friend class TSR_struct;
            friend class WIR_struct;
            friend class EPS_struct;
            friend class MIR_struct;
            friend class SDR_struct;
            friend class DTR_struct;
            friend class MRR_struct;
            friend class SBR_struct;
            friend class MPR_struct;
            friend class HBR_struct;
            friend class PTR_struct;
            friend class PLR_struct;
            friend class RDR_struct;
            friend class WRR_struct;
            friend class FAR_struct;
            friend class FTR_struct;
            friend class WCR_struct;
            friend class GDR_struct;
            friend class BPS_struct;
            friend class VUR_struct;
            friend class PSR_struct;
            friend class STR_struct;
        };
    }
}

