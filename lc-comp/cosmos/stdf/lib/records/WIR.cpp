#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & WIR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_GRP);
            length += DataTypes::SizeOf<DataTypes::_u4>(START_T);
            length += DataTypes::SizeOf<DataTypes::_cn>(WAFER_ID);

            writer._pos += length;
            SerializeHeader<Record::WIR>(strm,length);

            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_GRP);
            DataTypes::Serialize<DataTypes::_u4>(strm, START_T);
            DataTypes::Serialize<DataTypes::_cn>(strm, WAFER_ID);

            return strm;
        }
    }
}

