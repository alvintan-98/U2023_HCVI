#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & SDR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_GRP);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_CNT);
            length += DataTypes::SizeOf<DataTypes::_kxu1>(SITE_NUM, SITE_CNT, "SITE_NUM");
            length += DataTypes::SizeOf<DataTypes::_cn>(HAND_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(HAND_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(CARD_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(CARD_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(LOAD_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(LOAD_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(DIB_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(DIB_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(CABL_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(CABL_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(CONT_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(CONT_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(LASR_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(LASR_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(EXTR_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(EXTR_ID);

            writer._pos += length;
            SerializeHeader<Record::SDR>(strm,length);

            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_GRP);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_CNT);
            DataTypes::Serialize<DataTypes::_kxu1>(strm, SITE_NUM, SITE_CNT);
            DataTypes::Serialize<DataTypes::_cn>(strm, HAND_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, HAND_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, CARD_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, CARD_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, LOAD_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, LOAD_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, DIB_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, DIB_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, CABL_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, CABL_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, CONT_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, CONT_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, LASR_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, LASR_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, EXTR_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, EXTR_ID);

            return strm;
        }
    }
}

