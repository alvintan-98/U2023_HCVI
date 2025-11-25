#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & PLR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            // Name of array passed in for error message if there are not enough records in the array
            // to output GRP_CNT of them
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u2>(GRP_CNT);
            length += DataTypes::SizeOf<DataTypes::_kxu2>(GRP_INDX, GRP_CNT, "GRP_INDX");
            length += DataTypes::SizeOf<DataTypes::_kxu2>(GRP_MODE, GRP_CNT, "GRP_MODE");
            length += DataTypes::SizeOf<DataTypes::_kxu1>(GRP_RADX, GRP_CNT, "GRP_RADX");
            length += DataTypes::SizeOf<DataTypes::_kxcn>(PGM_CHAR, GRP_CNT, "PGM_CHAR");
            length += DataTypes::SizeOf<DataTypes::_kxcn>(RTN_CHAR, GRP_CNT, "RTN_CHAR");
            length += DataTypes::SizeOf<DataTypes::_kxcn>(PGM_CHAL, GRP_CNT, "PGM_CHAL");
            length += DataTypes::SizeOf<DataTypes::_kxcn>(RTN_CHAL, GRP_CNT, "RTN_CHAL");

            writer._pos += length;
            SerializeHeader<Record::PLR>(strm,length);

            DataTypes::Serialize<DataTypes::_u2>(strm, GRP_CNT);
            DataTypes::Serialize<DataTypes::_kxu2>(strm, GRP_INDX, GRP_CNT);
            DataTypes::Serialize<DataTypes::_kxu2>(strm, GRP_MODE, GRP_CNT);
            DataTypes::Serialize<DataTypes::_kxu1>(strm, GRP_RADX, GRP_CNT);
            DataTypes::Serialize<DataTypes::_kxcn>(strm, PGM_CHAR, GRP_CNT);
            DataTypes::Serialize<DataTypes::_kxcn>(strm, RTN_CHAR, GRP_CNT);
            DataTypes::Serialize<DataTypes::_kxcn>(strm, PGM_CHAL, GRP_CNT);
            DataTypes::Serialize<DataTypes::_kxcn>(strm, RTN_CHAL, GRP_CNT);

            return strm;
        }
    }
}

