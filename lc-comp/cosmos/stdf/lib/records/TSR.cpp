#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & TSR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            _cbitset optFlag = OPT_FLAG;

            optFlag.set(3); // Must be set according to the spec
            optFlag.set(6); // Must be set according to the spec
            optFlag.set(7); // Must be set according to the spec

            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_NUM);
            length += DataTypes::SizeOf<DataTypes::_c1>(TEST_TYP);
            length += DataTypes::SizeOf<DataTypes::_u4>(TEST_NUM);
            length += DataTypes::SizeOf<DataTypes::_u4>(EXEC_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(FAIL_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(ALRM_CNT);
            length += DataTypes::SizeOf<DataTypes::_cn>(TEST_NAM);
            length += DataTypes::SizeOf<DataTypes::_cn>(SEQ_NAME);
            length += DataTypes::SizeOf<DataTypes::_cn>(TEST_LBL);
            length += DataTypes::SizeOf<DataTypes::_cbitset>(optFlag);
            length += DataTypes::SizeOf<DataTypes::_r4>(TEST_TIM);
            length += DataTypes::SizeOf<DataTypes::_r4>(TEST_MIN);
            length += DataTypes::SizeOf<DataTypes::_r4>(TEST_MAX);
            length += DataTypes::SizeOf<DataTypes::_r4>(TST_SUMS);
            length += DataTypes::SizeOf<DataTypes::_r4>(TST_SQRS);

            writer._pos += length;
            SerializeHeader<Record::TSR>(strm,length);

            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_NUM);
            DataTypes::Serialize<DataTypes::_c1>(strm, TEST_TYP);
            DataTypes::Serialize<DataTypes::_u4>(strm, TEST_NUM);
            DataTypes::Serialize<DataTypes::_u4>(strm, EXEC_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, FAIL_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, ALRM_CNT);
            DataTypes::Serialize<DataTypes::_cn>(strm, TEST_NAM);
            DataTypes::Serialize<DataTypes::_cn>(strm, SEQ_NAME);
            DataTypes::Serialize<DataTypes::_cn>(strm, TEST_LBL);
            DataTypes::Serialize<DataTypes::_cbitset>(strm, optFlag);
            DataTypes::Serialize<DataTypes::_r4>(strm, TEST_TIM);
            DataTypes::Serialize<DataTypes::_r4>(strm, TEST_MIN);
            DataTypes::Serialize<DataTypes::_r4>(strm, TEST_MAX);
            DataTypes::Serialize<DataTypes::_r4>(strm, TST_SUMS);
            DataTypes::Serialize<DataTypes::_r4>(strm, TST_SQRS);

            return strm;
        }
    }
}

