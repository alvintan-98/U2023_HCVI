#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & MRR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u4>(FINISH_T);
            length += DataTypes::SizeOf<DataTypes::_c1>(DISP_COD);
            length += DataTypes::SizeOf<DataTypes::_cn>(USR_DESC);
            length += DataTypes::SizeOf<DataTypes::_cn>(EXC_DESC);

            writer._pos += length;
            SerializeHeader<Record::MRR>(strm,length);

            DataTypes::Serialize<DataTypes::_u4>(strm, FINISH_T);
            DataTypes::Serialize<DataTypes::_c1>(strm, DISP_COD);
            DataTypes::Serialize<DataTypes::_cn>(strm, USR_DESC);
            DataTypes::Serialize<DataTypes::_cn>(strm, EXC_DESC);

            return strm;
        }
    }
}

