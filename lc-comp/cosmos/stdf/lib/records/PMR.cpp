#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & PMR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u2>(PMR_INDX);
            length += DataTypes::SizeOf<DataTypes::_u2>(CHAN_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(CHAN_NAM);
            length += DataTypes::SizeOf<DataTypes::_cn>(PHY_NAM);
            length += DataTypes::SizeOf<DataTypes::_cn>(LOG_NAM);
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_NUM);

            writer._pos += length;
            SerializeHeader<Record::PMR>(strm,length);

            DataTypes::Serialize<DataTypes::_u2>(strm, PMR_INDX);
            DataTypes::Serialize<DataTypes::_u2>(strm, CHAN_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, CHAN_NAM);
            DataTypes::Serialize<DataTypes::_cn>(strm, PHY_NAM);
            DataTypes::Serialize<DataTypes::_cn>(strm, LOG_NAM);
            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_NUM);

            return strm;
        }
    }
}

