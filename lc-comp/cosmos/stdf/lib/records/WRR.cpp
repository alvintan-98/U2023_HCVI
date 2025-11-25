#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & WRR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_GRP);
            length += DataTypes::SizeOf<DataTypes::_u4>(FINISH_T);
            length += DataTypes::SizeOf<DataTypes::_u4>(PART_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(RTST_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(ABRT_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(GOOD_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(FUNC_CNT);
            length += DataTypes::SizeOf<DataTypes::_cn>(WAFER_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(FABWF_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(FRAME_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(MASK_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(USR_DESC);
            length += DataTypes::SizeOf<DataTypes::_cn>(EXC_DESC);

            writer._pos += length;
            SerializeHeader<Record::WRR>(strm,length);

            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_GRP);
            DataTypes::Serialize<DataTypes::_u4>(strm, FINISH_T);
            DataTypes::Serialize<DataTypes::_u4>(strm, PART_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, RTST_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, ABRT_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, GOOD_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, FUNC_CNT);
            DataTypes::Serialize<DataTypes::_cn>(strm, WAFER_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, FABWF_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, FRAME_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, MASK_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, USR_DESC);
            DataTypes::Serialize<DataTypes::_cn>(strm, EXC_DESC);

            return strm;
        }
    }
}

