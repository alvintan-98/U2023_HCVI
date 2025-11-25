#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & RDR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u2>(NUM_BINS);
            length += DataTypes::SizeOf<DataTypes::_kxu2>(RTST_BIN, NUM_BINS, "RTST_BIN");

            writer._pos += length;
            SerializeHeader<Record::RDR>(strm,length);

            DataTypes::Serialize<DataTypes::_u2>(strm, NUM_BINS);
            DataTypes::Serialize<DataTypes::_kxu2>(strm, RTST_BIN, NUM_BINS);

            return strm;
        }
    }
}

