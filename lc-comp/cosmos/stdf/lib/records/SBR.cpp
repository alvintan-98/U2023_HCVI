#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & SBR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_NUM);
            length += DataTypes::SizeOf<DataTypes::_u2>(SBIN_NUM);
            length += DataTypes::SizeOf<DataTypes::_u4>(SBIN_CNT);
            length += DataTypes::SizeOf<DataTypes::_c1>(SBIN_PF);
            length += DataTypes::SizeOf<DataTypes::_cn>(SBIN_NAM);

            writer._pos += length;
            SerializeHeader<Record::SBR>(strm,length);

            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_NUM);
            DataTypes::Serialize<DataTypes::_u2>(strm, SBIN_NUM);
            DataTypes::Serialize<DataTypes::_u4>(strm, SBIN_CNT);
            DataTypes::Serialize<DataTypes::_c1>(strm, SBIN_PF);
            DataTypes::Serialize<DataTypes::_cn>(strm, SBIN_NAM);

            return strm;
        }
    }
}

