#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & ATR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u4>(MOD_TIM);
            length += DataTypes::SizeOf<DataTypes::_cn>(CMD_LINE);

            writer._pos += length;
            SerializeHeader<Record::ATR>(strm,length);

            DataTypes::Serialize<DataTypes::_u4>(strm, MOD_TIM);
            DataTypes::Serialize<DataTypes::_cn>(strm, CMD_LINE);

            return strm;
        }
    }
}

