#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & PRR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_NUM);
            length += DataTypes::SizeOf<DataTypes::_b1>(PART_FLG);
            length += DataTypes::SizeOf<DataTypes::_u2>(NUM_TEST);
            length += DataTypes::SizeOf<DataTypes::_u2>(HARD_BIN);
            length += DataTypes::SizeOf<DataTypes::_u2>(SOFT_BIN);
            length += DataTypes::SizeOf<DataTypes::_i2>(X_COORD);
            length += DataTypes::SizeOf<DataTypes::_i2>(Y_COORD);
            length += DataTypes::SizeOf<DataTypes::_u4>(TEST_T);
            length += DataTypes::SizeOf<DataTypes::_cn>(PART_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(PART_TXT);
            length += DataTypes::SizeOf<DataTypes::_bn>(PART_FIX);

            writer._pos += length;
            SerializeHeader<Record::PRR>(strm,length);

            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_NUM);
            DataTypes::Serialize<DataTypes::_b1>(strm, PART_FLG);
            DataTypes::Serialize<DataTypes::_u2>(strm, NUM_TEST);
            DataTypes::Serialize<DataTypes::_u2>(strm, HARD_BIN);
            DataTypes::Serialize<DataTypes::_u2>(strm, SOFT_BIN);
            DataTypes::Serialize<DataTypes::_i2>(strm, X_COORD);
            DataTypes::Serialize<DataTypes::_i2>(strm, Y_COORD);
            DataTypes::Serialize<DataTypes::_u4>(strm, TEST_T);
            DataTypes::Serialize<DataTypes::_cn>(strm, PART_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, PART_TXT);
            DataTypes::Serialize<DataTypes::_bn>(strm, PART_FIX);

            return strm;
        }
    }
}

