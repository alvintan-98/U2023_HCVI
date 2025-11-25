#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & EPS_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Empty record - only output the header
            int length = 0;

            writer._pos += length;
            SerializeHeader<Record::EPS>(strm,length);

            return strm;
        }
    }
}

