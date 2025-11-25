#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & PCR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_NUM);
            length += DataTypes::SizeOf<DataTypes::_u4>(PART_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(RTST_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(ABRT_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(GOOD_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(FUNC_CNT);

            writer._pos += length;
            SerializeHeader<Record::PCR>(strm,length);

            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_NUM);
            DataTypes::Serialize<DataTypes::_u4>(strm, PART_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, RTST_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, ABRT_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, GOOD_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, FUNC_CNT);

            return strm;
        }
    }
}

