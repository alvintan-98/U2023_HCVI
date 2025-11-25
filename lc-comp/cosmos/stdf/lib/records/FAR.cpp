#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & FAR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u1>(CPU_TYPE);
            length += DataTypes::SizeOf<DataTypes::_u1>(STDF_VER);

            writer._pos += length;
            SerializeHeader<Record::FAR>(strm,length);

            DataTypes::Serialize<DataTypes::_u1>(strm, CPU_TYPE);
            DataTypes::Serialize<DataTypes::_u1>(strm, STDF_VER);

            return strm;
        }
    }
}

