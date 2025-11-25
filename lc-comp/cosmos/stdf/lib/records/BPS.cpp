#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & BPS_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_cn>(SEQ_NAME);

            writer._pos += length;
            SerializeHeader<Record::BPS>(strm,length);

            DataTypes::Serialize<DataTypes::_cn>(strm, SEQ_NAME);

            return strm;
        }
    }
}

