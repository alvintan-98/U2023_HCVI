#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & MIR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_u4>(SETUP_T);
            length += DataTypes::SizeOf<DataTypes::_u4>(START_T);
            length += DataTypes::SizeOf<DataTypes::_u1>(STAT_NUM);
            length += DataTypes::SizeOf<DataTypes::_c1>(MODE_COD);
            length += DataTypes::SizeOf<DataTypes::_c1>(RTST_COD);
            length += DataTypes::SizeOf<DataTypes::_c1>(PROT_COD);
            length += DataTypes::SizeOf<DataTypes::_u2>(BURN_TIM);
            length += DataTypes::SizeOf<DataTypes::_c1>(CMOD_COD);
            length += DataTypes::SizeOf<DataTypes::_cn>(LOT_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(PART_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(NODE_NAM);
            length += DataTypes::SizeOf<DataTypes::_cn>(TSTR_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(JOB_NAM);
            length += DataTypes::SizeOf<DataTypes::_cn>(JOB_REV);
            length += DataTypes::SizeOf<DataTypes::_cn>(SBLOT_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(OPER_NAM);
            length += DataTypes::SizeOf<DataTypes::_cn>(EXEC_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(EXEC_VER);
            length += DataTypes::SizeOf<DataTypes::_cn>(TEST_COD);
            length += DataTypes::SizeOf<DataTypes::_cn>(TST_TEMP);
            length += DataTypes::SizeOf<DataTypes::_cn>(USER_TXT);
            length += DataTypes::SizeOf<DataTypes::_cn>(AUX_FILE);
            length += DataTypes::SizeOf<DataTypes::_cn>(PKG_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(FAMLY_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(DATE_COD);
            length += DataTypes::SizeOf<DataTypes::_cn>(FACIL_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(FLOOR_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(PROC_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(OPER_FRQ);
            length += DataTypes::SizeOf<DataTypes::_cn>(SPEC_NAM);
            length += DataTypes::SizeOf<DataTypes::_cn>(SPEC_VER);
            length += DataTypes::SizeOf<DataTypes::_cn>(FLOW_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(SETUP_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(DSGN_REV);
            length += DataTypes::SizeOf<DataTypes::_cn>(ENG_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(ROM_COD);
            length += DataTypes::SizeOf<DataTypes::_cn>(SERL_NUM);
            length += DataTypes::SizeOf<DataTypes::_cn>(SUPR_NAM);

            writer._pos += length;
            SerializeHeader<Record::MIR>(strm,length);

            DataTypes::Serialize<DataTypes::_u4>(strm, SETUP_T);
            DataTypes::Serialize<DataTypes::_u4>(strm, START_T);
            DataTypes::Serialize<DataTypes::_u1>(strm, STAT_NUM);
            DataTypes::Serialize<DataTypes::_c1>(strm, MODE_COD);
            DataTypes::Serialize<DataTypes::_c1>(strm, RTST_COD);
            DataTypes::Serialize<DataTypes::_c1>(strm, PROT_COD);
            DataTypes::Serialize<DataTypes::_u2>(strm, BURN_TIM);
            DataTypes::Serialize<DataTypes::_c1>(strm, CMOD_COD);
            DataTypes::Serialize<DataTypes::_cn>(strm, LOT_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, PART_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, NODE_NAM);
            DataTypes::Serialize<DataTypes::_cn>(strm, TSTR_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, JOB_NAM);
            DataTypes::Serialize<DataTypes::_cn>(strm, JOB_REV);
            DataTypes::Serialize<DataTypes::_cn>(strm, SBLOT_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, OPER_NAM);
            DataTypes::Serialize<DataTypes::_cn>(strm, EXEC_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, EXEC_VER);
            DataTypes::Serialize<DataTypes::_cn>(strm, TEST_COD);
            DataTypes::Serialize<DataTypes::_cn>(strm, TST_TEMP);
            DataTypes::Serialize<DataTypes::_cn>(strm, USER_TXT);
            DataTypes::Serialize<DataTypes::_cn>(strm, AUX_FILE);
            DataTypes::Serialize<DataTypes::_cn>(strm, PKG_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, FAMLY_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, DATE_COD);
            DataTypes::Serialize<DataTypes::_cn>(strm, FACIL_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, FLOOR_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, PROC_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, OPER_FRQ);
            DataTypes::Serialize<DataTypes::_cn>(strm, SPEC_NAM);
            DataTypes::Serialize<DataTypes::_cn>(strm, SPEC_VER);
            DataTypes::Serialize<DataTypes::_cn>(strm, FLOW_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, SETUP_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, DSGN_REV);
            DataTypes::Serialize<DataTypes::_cn>(strm, ENG_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, ROM_COD);
            DataTypes::Serialize<DataTypes::_cn>(strm, SERL_NUM);
            DataTypes::Serialize<DataTypes::_cn>(strm, SUPR_NAM);

            return strm;
        }
    }
}

