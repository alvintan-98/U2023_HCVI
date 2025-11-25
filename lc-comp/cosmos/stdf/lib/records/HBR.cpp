#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & HBR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_NUM);
            length += DataTypes::SizeOf<DataTypes::_u2>(HBIN_NUM);
            length += DataTypes::SizeOf<DataTypes::_u4>(HBIN_CNT);
            length += DataTypes::SizeOf<DataTypes::_c1>(HBIN_PF);
            length += DataTypes::SizeOf<DataTypes::_cn>(HBIN_NAM);

            writer._pos += length;
            SerializeHeader<Record::HBR>(strm,length);

            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_NUM);
            DataTypes::Serialize<DataTypes::_u2>(strm, HBIN_NUM);
            DataTypes::Serialize<DataTypes::_u4>(strm, HBIN_CNT);
            DataTypes::Serialize<DataTypes::_c1>(strm, HBIN_PF);
            DataTypes::Serialize<DataTypes::_cn>(strm, HBIN_NAM);

            return strm;
        }
    }
}

