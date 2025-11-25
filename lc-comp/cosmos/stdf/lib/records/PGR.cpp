#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & PGR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u2>(GRP_INDX);
            length += DataTypes::SizeOf<DataTypes::_cn>(GRP_NAM);
            length += DataTypes::SizeOf<DataTypes::_u2>(INDX_CNT);
            length += DataTypes::SizeOf<DataTypes::_kxu2>(PMR_INDX, INDX_CNT, "PMR_INDX");

            writer._pos += length;
            SerializeHeader<Record::PGR>(strm,length);

            DataTypes::Serialize<DataTypes::_u2>(strm, GRP_INDX);
            DataTypes::Serialize<DataTypes::_cn>(strm, GRP_NAM);
            DataTypes::Serialize<DataTypes::_u2>(strm, INDX_CNT);
            DataTypes::Serialize<DataTypes::_kxu2>(strm, PMR_INDX, INDX_CNT);

            return strm;
        }
    }
}

