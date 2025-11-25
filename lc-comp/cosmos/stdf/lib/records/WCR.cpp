#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & WCR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_r4>(WAFR_SIZ);
            length += DataTypes::SizeOf<DataTypes::_r4>(DIE_HT);
            length += DataTypes::SizeOf<DataTypes::_r4>(DIE_WID);
            length += DataTypes::SizeOf<DataTypes::_u1>(WF_UNITS);
            length += DataTypes::SizeOf<DataTypes::_c1>(WF_FLAT);
            length += DataTypes::SizeOf<DataTypes::_i2>(CENTER_X);
            length += DataTypes::SizeOf<DataTypes::_i2>(CENTER_Y);
            length += DataTypes::SizeOf<DataTypes::_c1>(POS_X);
            length += DataTypes::SizeOf<DataTypes::_c1>(POS_Y);

            writer._pos += length;
            SerializeHeader<Record::WCR>(strm,length);

            DataTypes::Serialize<DataTypes::_r4>(strm, WAFR_SIZ);
            DataTypes::Serialize<DataTypes::_r4>(strm, DIE_HT);
            DataTypes::Serialize<DataTypes::_r4>(strm, DIE_WID);
            DataTypes::Serialize<DataTypes::_u1>(strm, WF_UNITS);
            DataTypes::Serialize<DataTypes::_c1>(strm, WF_FLAT);
            DataTypes::Serialize<DataTypes::_i2>(strm, CENTER_X);
            DataTypes::Serialize<DataTypes::_i2>(strm, CENTER_Y);
            DataTypes::Serialize<DataTypes::_c1>(strm, POS_X);
            DataTypes::Serialize<DataTypes::_c1>(strm, POS_Y);

            return strm;
        }
    }
}

