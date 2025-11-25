#include <internal/STDFv4RecordSerialize.h>
#include <internal/STDFv4FirstRecordContext.h>

#include <stdexcept>
#include <limits>

namespace LTXC
{
    namespace STDFv4
    {
        std::ostream & PSR_struct::serialize(std::ostream & strm, Writer & writer) const
        {
            _cbitset optFlag = OPT_FLG;
            // Simple serialize: Find length, serialize header, serialize data
            int length = 0;
            length += DataTypes::SizeOf<DataTypes::_b1>(CONT_FLG);
            length += DataTypes::SizeOf<DataTypes::_u2>(PSR_INDX);
            length += DataTypes::SizeOf<DataTypes::_cn>(PSR_NAME);
            length += DataTypes::SizeOf<DataTypes::_b1>(OPT_FLG);
            length += DataTypes::SizeOf<DataTypes::_u2>(TOTP_CNT);
            int overhead = length;
            length += DataTypes::SizeOf<DataTypes::_u2>(LOCP_CNT);
            length += DataTypes::SizeOf<DataTypes::_kxu8>(PAT_BGN, LOCP_CNT, "PAT_BGN");
            length += DataTypes::SizeOf<DataTypes::_kxu8>(PAT_END, LOCP_CNT, "PAT_END");
            length += DataTypes::SizeOf<DataTypes::_kxcn>(PAT_FILE, LOCP_CNT, "PAT_FILE");
            if (optFlag.test(0) == false) length += DataTypes::SizeOf<DataTypes::_kxcn>(PAT_LBL, LOCP_CNT, "PAT_LBL");
            if (optFlag.test(1) == false) length += DataTypes::SizeOf<DataTypes::_kxcn>(FILE_UID, LOCP_CNT, "FILE_UID");
            if (optFlag.test(2) == false) length += DataTypes::SizeOf<DataTypes::_kxcn>(ATPG_DSC, LOCP_CNT, "ATPG_DSC");
            if (optFlag.test(3) == false) length += DataTypes::SizeOf<DataTypes::_kxcn>(SRC_ID, LOCP_CNT, "SRC_ID");

            // need to break this into multiple records if length > std::numeric_limits<_u2>::max()
            if (length > std::numeric_limits<_u2>::max())
            {
                // The PSR supports CONT records to spread large records over multiple 64K packets (limit of STDFv4).
                // In this case all the arrays share the same size variable so splitting records into multiple has
                // to be done by reducing the number of elements for the set of records for each packet.
                int bytes_per_rec = std::numeric_limits<_u2>::max() - overhead;       // bytes available per record
                int nrecs = LOCP_CNT;
                bool done = false;
                int start = 0, len = 0, index = 0;
                while(done == false)
                {
                    int local_len = 0;
                    local_len += DataTypes::SizeOf<DataTypes::_u8>(PAT_BGN[index]);
                    local_len += DataTypes::SizeOf<DataTypes::_u8>(PAT_END[index]);
                    local_len += DataTypes::SizeOf<DataTypes::_cn>(PAT_FILE[index]);
                    if (optFlag.test(0) == false) local_len += DataTypes::SizeOf<DataTypes::_cn>(PAT_LBL[index]);
                    if (optFlag.test(1) == false) local_len += DataTypes::SizeOf<DataTypes::_cn>(FILE_UID[index]);
                    if (optFlag.test(2) == false) local_len += DataTypes::SizeOf<DataTypes::_cn>(ATPG_DSC[index]);
                    if (optFlag.test(3) == false) local_len += DataTypes::SizeOf<DataTypes::_cn>(SRC_ID[index]);
                    if (((len +  local_len) > bytes_per_rec) || (index == (nrecs - 1)))
                    {
                        if (index == (nrecs - 1))
                        {
                            done = true;
                            index++;            // need to have size, not last index
                        }
                        PSR_struct psr;
                        psr.CONT_FLG = done ? 0 : 1;
                        psr.PSR_INDX = PSR_INDX;
                        psr.PSR_NAME = PSR_NAME;
                        psr.TOTP_CNT = TOTP_CNT;
                        int rsize = index - start;
                        psr.LOCP_CNT = rsize;
                        psr.PAT_BGN.resize(rsize);
                        psr.PAT_END.resize(rsize);
                        psr.PAT_FILE.resize(rsize);
                        if (optFlag.test(0) == false) psr.PAT_LBL.resize(rsize);
                        if (optFlag.test(1) == false) psr.FILE_UID.resize(rsize);
                        if (optFlag.test(2) == false) psr.ATPG_DSC.resize(rsize);
                        if (optFlag.test(3) == false) psr.SRC_ID.resize(rsize);
                        for (int ii = 0; ii < rsize; ii++)
                        {
                            psr.PAT_BGN[ii] = PAT_BGN[start + ii];
                            psr.PAT_END[ii] = PAT_END[start + ii];
                            psr.PAT_FILE[ii] = PAT_FILE[start + ii];
                            if (optFlag.test(0) == false) psr.PAT_LBL[ii] = PAT_LBL[start + ii];
                            if (optFlag.test(1) == false) psr.FILE_UID[ii] = FILE_UID[start + ii];
                            if (optFlag.test(2) == false) psr.ATPG_DSC[ii] = ATPG_DSC[start + ii];
                            if (optFlag.test(3) == false) psr.SRC_ID[ii] = SRC_ID[start + ii];
                        }
                        psr.serialize(strm, writer);
                        len = 0;
                        start = index;
                    }
                    len += local_len; 
                    index++;
                }
                return strm;
            }

            writer._pos += length;
            SerializeHeader<Record::PSR>(strm,length);

            DataTypes::Serialize<DataTypes::_b1>(strm, CONT_FLG);
            DataTypes::Serialize<DataTypes::_u2>(strm, PSR_INDX);
            DataTypes::Serialize<DataTypes::_cn>(strm, PSR_NAME);
            DataTypes::Serialize<DataTypes::_b1>(strm, OPT_FLG);
            DataTypes::Serialize<DataTypes::_u2>(strm, TOTP_CNT);
            DataTypes::Serialize<DataTypes::_u2>(strm, LOCP_CNT);
            DataTypes::Serialize<DataTypes::_kxu8>(strm, PAT_BGN, LOCP_CNT);
            DataTypes::Serialize<DataTypes::_kxu8>(strm, PAT_END, LOCP_CNT);
            DataTypes::Serialize<DataTypes::_kxcn>(strm, PAT_FILE, LOCP_CNT);
            if (optFlag.test(0) == false) DataTypes::Serialize<DataTypes::_kxcn>(strm, PAT_LBL, LOCP_CNT);
            if (optFlag.test(1) == false) DataTypes::Serialize<DataTypes::_kxcn>(strm, FILE_UID, LOCP_CNT);
            if (optFlag.test(2) == false) DataTypes::Serialize<DataTypes::_kxcn>(strm, ATPG_DSC, LOCP_CNT);
            if (optFlag.test(3) == false) DataTypes::Serialize<DataTypes::_kxcn>(strm, SRC_ID, LOCP_CNT);

            return strm;
        }
    }
}

