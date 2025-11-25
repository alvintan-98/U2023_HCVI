#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        static void ClearArrays(STR_struct &rec)
        {
            rec.CYCO_CNT = 0;
            rec.CYC_OFST.clear();
            rec.PMR_CNT = 0;
            rec.PMR_INDX.clear();
            rec.CHN_CNT = 0;
            rec.CHN_NUM.clear();
            rec.EXP_CNT = 0;
            rec.EXP_DATA.clear();
            rec.CAP_CNT = 0;
            rec.CAP_DATA.clear();
            rec.NEW_CNT = 0;
            rec.NEW_DATA.clear();
            rec.PAT_CNT = 0;
            rec.PAT_NUM.clear();
            rec.BPOS_CNT = 0;
            rec.BIT_POS.clear();
            rec.USR1_CNT = 0;
            rec.USR1.clear();
            rec.USR2_CNT = 0;
            rec.USR2.clear();
            rec.USR3_CNT = 0;
            rec.USR3.clear();
            rec.TXT_CNT = 0;
            rec.USER_TXT.clear();
        }

        template<DataTypes::TYPES TYPE, class T>
        static unsigned int TransferArrayData(int &bytes_remaining, int start, const T& from, T &to)
        {
            int len = from.size();
            for (int ii = start; ii < len; ii++) {
                int next = DataTypes::SizeOf<TYPE>(from[ii]);
                if (next > bytes_remaining)
                    return ii;
                to.push_back(from[ii]);
                bytes_remaining -= next;
            }
            return len;
        }

        std::ostream & STR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            _cbitset fmuFlags { static_cast<unsigned long long>(FMU_FLG) };

            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_b1>(CONT_FLG);
            length += DataTypes::SizeOf<DataTypes::_u4>(TEST_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(HEAD_NUM);
            length += DataTypes::SizeOf<DataTypes::_u1>(SITE_NUM);
            length += DataTypes::SizeOf<DataTypes::_u2>(PSR_REF);
            length += DataTypes::SizeOf<DataTypes::_b1>(TEST_FLG);
            length += DataTypes::SizeOf<DataTypes::_cn>(LOG_TYP);
            length += DataTypes::SizeOf<DataTypes::_cn>(TEST_TXT);
            length += DataTypes::SizeOf<DataTypes::_cn>(ALARM_ID);
            length += DataTypes::SizeOf<DataTypes::_cn>(PROG_TXT);
            length += DataTypes::SizeOf<DataTypes::_cn>(RSLT_TXT);
            length += DataTypes::SizeOf<DataTypes::_u1>(Z_VAL);
            length += DataTypes::SizeOf<DataTypes::_b1>(FMU_FLG);
            
            if (fmuFlags.test(0) && !fmuFlags.test(1))
                length += DataTypes::SizeOf<DataTypes::_dn>(MASK_MAP);
            if (fmuFlags.test(2) && !fmuFlags.test(3))
                length += DataTypes::SizeOf<DataTypes::_dn>(FAL_MAP);

            length += DataTypes::SizeOf<DataTypes::_u8>(CYC_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(TOTF_CNT);
            length += DataTypes::SizeOf<DataTypes::_u4>(TOTL_CNT);
            length += DataTypes::SizeOf<DataTypes::_u8>(CYC_BASE);
            length += DataTypes::SizeOf<DataTypes::_u4>(BIT_BASE);
            length += DataTypes::SizeOf<DataTypes::_u2>(COND_CNT);
            length += DataTypes::SizeOf<DataTypes::_u2>(LIM_CNT);
            length += DataTypes::SizeOf<DataTypes::_u1>(CYC_SIZE);
            length += DataTypes::SizeOf<DataTypes::_u1>(PMR_SIZE);
            length += DataTypes::SizeOf<DataTypes::_u1>(CHN_SIZE);
            length += DataTypes::SizeOf<DataTypes::_u1>(PAT_SIZE);
            length += DataTypes::SizeOf<DataTypes::_u1>(BIT_SIZE);
            length += DataTypes::SizeOf<DataTypes::_u1>(U1_SIZE);
            length += DataTypes::SizeOf<DataTypes::_u1>(U2_SIZE);
            length += DataTypes::SizeOf<DataTypes::_u1>(U3_SIZE);
            length += DataTypes::SizeOf<DataTypes::_u1>(UTX_SIZE);
            length += DataTypes::SizeOf<DataTypes::_u2>(CAP_BGN);
            length += DataTypes::SizeOf<DataTypes::_kxu2>(LIM_INDX, LIM_CNT, "LIM_INDX");
            length += DataTypes::SizeOf<DataTypes::_kxu4>(LIM_SPEC, LIM_CNT, "LIM_SPEC");
            length += DataTypes::SizeOf<DataTypes::_kxcn>(COND_LST, COND_CNT, "COND_LST");
            int overhead = length;
            length += sizeof(_u2);
            length += DataTypes::SizeOf<DataTypes::_kxu8>(CYC_OFST, CYCO_CNT, "CYC_OFST");
            length += sizeof(_u2);
            length += DataTypes::SizeOf<DataTypes::_kxu2>(PMR_INDX, PMR_CNT, "PMR_INDX");
            length += sizeof(_u2);
            length += DataTypes::SizeOf<DataTypes::_kxu4>(CHN_NUM, CHN_CNT, "CHN_NUM");
            length += sizeof(_u2);
            length += DataTypes::SizeOf<DataTypes::_kxu1>(EXP_DATA, EXP_CNT, "EXP_DATA");
            length += sizeof(_u2);
            length += DataTypes::SizeOf<DataTypes::_kxu1>(CAP_DATA, CAP_CNT, "CAP_DATA");
            length += sizeof(_u2);
            length += DataTypes::SizeOf<DataTypes::_kxu1>(NEW_DATA, NEW_CNT, "NEW_DATA");
            length += sizeof(_u2);
            length += DataTypes::SizeOf<DataTypes::_kxu2>(PAT_NUM, PAT_CNT, "PAT_NUM");
            length += sizeof(_u2);
            length += DataTypes::SizeOf<DataTypes::_kxu4>(BIT_POS, BPOS_CNT, "BIT_POS");
            length += DataTypes::SizeOf<DataTypes::_u2>(USR1_CNT);
            length += DataTypes::SizeOf<DataTypes::_kxu4>(USR1, USR1_CNT, "USR1");
            length += DataTypes::SizeOf<DataTypes::_u2>(USR2_CNT);
            length += DataTypes::SizeOf<DataTypes::_kxu2>(USR2, USR2_CNT, "USR2");
            length += DataTypes::SizeOf<DataTypes::_u2>(USR3_CNT);
            length += DataTypes::SizeOf<DataTypes::_kxu1>(USR3, USR3_CNT, "USR3");
            length += DataTypes::SizeOf<DataTypes::_u2>(TXT_CNT);
            length += DataTypes::SizeOf<DataTypes::_kxcn>(USER_TXT, TXT_CNT, "USER_TXT");

            if (length > 65535) {
                overhead += (12 * sizeof(_u2));     // 12 arrays from 
                int bytes_per_rec = 65535 - overhead;
                int bytes_remaining = bytes_per_rec;
                unsigned start = 0, prev_start = 0;
                STR_struct rec(*this);
                ClearArrays(rec);
                while((start = TransferArrayData<DataTypes::_u8>(bytes_remaining, start, CYC_OFST, rec.CYC_OFST)) < CYCO_CNT) {
                    rec.CONT_FLG = 1;
                    rec.CYCO_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.CYCO_CNT = start - prev_start;
                start = prev_start = 0;
                while((start = TransferArrayData<DataTypes::_u2>(bytes_remaining, start, PMR_INDX, rec.PMR_INDX)) < PMR_CNT) {
                    rec.CONT_FLG = 1;
                    rec.PMR_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.PMR_CNT = start - prev_start;
                start = prev_start = 0;
                while((start = TransferArrayData<DataTypes::_u4>(bytes_remaining, start, CHN_NUM, rec.CHN_NUM)) < CHN_CNT) {
                    rec.CONT_FLG = 1;
                    rec.CHN_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.CHN_CNT = start - prev_start;
                start = prev_start = 0;
                while((start = TransferArrayData<DataTypes::_u1>(bytes_remaining, start, EXP_DATA, rec.EXP_DATA)) < EXP_CNT) {
                    rec.CONT_FLG = 1;
                    rec.EXP_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.EXP_CNT = start - prev_start;
                start = prev_start = 0;
                while((start = TransferArrayData<DataTypes::_u1>(bytes_remaining, start, CAP_DATA, rec.CAP_DATA)) < CAP_CNT) {
                    rec.CONT_FLG = 1;
                    rec.CAP_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.CAP_CNT = start - prev_start;
                start = prev_start = 0;
                while((start = TransferArrayData<DataTypes::_u1>(bytes_remaining, start, NEW_DATA, rec.NEW_DATA)) < NEW_CNT) {
                    rec.CONT_FLG = 1;
                    rec.NEW_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.NEW_CNT = start - prev_start;
                start = prev_start = 0;
                while((start = TransferArrayData<DataTypes::_u2>(bytes_remaining, start, PAT_NUM, rec.PAT_NUM)) < PAT_CNT) {
                    rec.CONT_FLG = 1;
                    rec.PAT_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.PAT_CNT = start - prev_start;
                start = prev_start = 0;
                while((start = TransferArrayData<DataTypes::_u4>(bytes_remaining, start, BIT_POS, rec.BIT_POS)) < BPOS_CNT) {
                    rec.CONT_FLG = 1;
                    rec.BPOS_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.BPOS_CNT = start - prev_start;
                start = prev_start = 0;
                while((start = TransferArrayData<DataTypes::_u4>(bytes_remaining, start, USR1, rec.USR1)) < USR1_CNT) {
                    rec.CONT_FLG = 1;
                    rec.USR1_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.USR1_CNT = start - prev_start;
                start = prev_start = 0;
                while((start = TransferArrayData<DataTypes::_u2>(bytes_remaining, start, USR2, rec.USR2)) < USR2_CNT) {
                    rec.CONT_FLG = 1;
                    rec.USR2_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.USR2_CNT = start - prev_start;
                start = prev_start = 0;
                while((start = TransferArrayData<DataTypes::_u1>(bytes_remaining, start, USR3, rec.USR3)) < USR3_CNT) {
                    rec.CONT_FLG = 1;
                    rec.USR3_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.USR3_CNT = start - prev_start;
                start = prev_start = 0;
                while((start = TransferArrayData<DataTypes::_cn>(bytes_remaining, start, USER_TXT, rec.USER_TXT)) < TXT_CNT) {
                    rec.CONT_FLG = 1;
                    rec.TXT_CNT = start - prev_start;
                    rec.serialize(strm, writer);
                    ClearArrays(rec);
                    prev_start = start; 
                    bytes_remaining = bytes_per_rec;
                }
                if (start > prev_start)
                    rec.TXT_CNT = start - prev_start;
                if (bytes_remaining <  bytes_per_rec) {
                    rec.CONT_FLG = 0;
                    rec.serialize(strm, writer);
                }
                return strm;
            }

            writer._pos += length;
            SerializeHeader<Record::STR>(strm,length);

            DataTypes::Serialize<DataTypes::_b1>(strm, CONT_FLG);
            DataTypes::Serialize<DataTypes::_u4>(strm, TEST_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, HEAD_NUM);
            DataTypes::Serialize<DataTypes::_u1>(strm, SITE_NUM);
            DataTypes::Serialize<DataTypes::_u2>(strm, PSR_REF);
            DataTypes::Serialize<DataTypes::_b1>(strm, TEST_FLG);
            DataTypes::Serialize<DataTypes::_cn>(strm, LOG_TYP);
            DataTypes::Serialize<DataTypes::_cn>(strm, TEST_TXT);
            DataTypes::Serialize<DataTypes::_cn>(strm, ALARM_ID);
            DataTypes::Serialize<DataTypes::_cn>(strm, PROG_TXT);
            DataTypes::Serialize<DataTypes::_cn>(strm, RSLT_TXT);
            DataTypes::Serialize<DataTypes::_u1>(strm, Z_VAL);
            DataTypes::Serialize<DataTypes::_b1>(strm, FMU_FLG);
            if (fmuFlags.test(0) && !fmuFlags.test(1))
                DataTypes::Serialize<DataTypes::_dn>(strm, MASK_MAP);
            if (fmuFlags.test(2) && !fmuFlags.test(3))
                DataTypes::Serialize<DataTypes::_dn>(strm, FAL_MAP);
            DataTypes::Serialize<DataTypes::_u8>(strm, CYC_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, TOTF_CNT);
            DataTypes::Serialize<DataTypes::_u4>(strm, TOTL_CNT);
            DataTypes::Serialize<DataTypes::_u8>(strm, CYC_BASE);
            DataTypes::Serialize<DataTypes::_u4>(strm, BIT_BASE);
            DataTypes::Serialize<DataTypes::_u2>(strm, COND_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, LIM_CNT);
            DataTypes::Serialize<DataTypes::_u1>(strm, CYC_SIZE);
            DataTypes::Serialize<DataTypes::_u1>(strm, PMR_SIZE);
            DataTypes::Serialize<DataTypes::_u1>(strm, CHN_SIZE);
            DataTypes::Serialize<DataTypes::_u1>(strm, PAT_SIZE);
            DataTypes::Serialize<DataTypes::_u1>(strm, BIT_SIZE);
            DataTypes::Serialize<DataTypes::_u1>(strm, U1_SIZE);
            DataTypes::Serialize<DataTypes::_u1>(strm, U2_SIZE);
            DataTypes::Serialize<DataTypes::_u1>(strm, U3_SIZE);
            DataTypes::Serialize<DataTypes::_u1>(strm, UTX_SIZE);
            DataTypes::Serialize<DataTypes::_u2>(strm, CAP_BGN);
            DataTypes::Serialize<DataTypes::_kxu2>(strm, LIM_INDX, LIM_CNT);
            DataTypes::Serialize<DataTypes::_kxu4>(strm, LIM_SPEC, LIM_CNT);
            DataTypes::Serialize<DataTypes::_kxcn>(strm, COND_LST, COND_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, _u2(CYCO_CNT));
            DataTypes::Serialize<DataTypes::_kxu8>(strm, CYC_OFST, CYCO_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, _u2(PMR_CNT));
            DataTypes::Serialize<DataTypes::_kxu2>(strm, PMR_INDX, PMR_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, _u2(CHN_CNT));
            DataTypes::Serialize<DataTypes::_kxu4>(strm, CHN_NUM, CHN_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, _u2(EXP_CNT));
            DataTypes::Serialize<DataTypes::_kxu1>(strm, EXP_DATA, EXP_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, _u2(CAP_CNT));
            DataTypes::Serialize<DataTypes::_kxu1>(strm, CAP_DATA, CAP_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, _u2(NEW_CNT));
            DataTypes::Serialize<DataTypes::_kxu1>(strm, NEW_DATA, NEW_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, _u2(PAT_CNT));
            DataTypes::Serialize<DataTypes::_kxu2>(strm, PAT_NUM, PAT_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, _u2(BPOS_CNT));
            DataTypes::Serialize<DataTypes::_kxu4>(strm, BIT_POS, BPOS_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, USR1_CNT);
            DataTypes::Serialize<DataTypes::_kxu4>(strm, USR1, USR1_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, USR2_CNT);
            DataTypes::Serialize<DataTypes::_kxu2>(strm, USR2, USR2_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, USR3_CNT);
            DataTypes::Serialize<DataTypes::_kxu1>(strm, USR3, USR3_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, TXT_CNT);
            DataTypes::Serialize<DataTypes::_kxcn>(strm, USER_TXT, TXT_CNT);
            return strm;
        }
    }
}

